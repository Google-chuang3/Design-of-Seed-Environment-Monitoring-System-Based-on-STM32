package com.example.seed;

import android.os.Bundle;
import android.os.Handler;
import android.view.View;
import android.widget.TextView;
import androidx.appcompat.app.AlertDialog;
import androidx.appcompat.app.AppCompatActivity;
import androidx.cardview.widget.CardView;
import androidx.core.widget.NestedScrollView;
import okhttp3.*;
import org.json.JSONArray;
import org.json.JSONObject;
import java.io.IOException;
import java.text.SimpleDateFormat;
import java.util.Date;
import java.util.Locale;
import java.util.concurrent.TimeUnit;

public class MainActivity extends AppCompatActivity {

    // 硬编码的 OneNET 配置
    private static final String PRODUCT_ID = "jHPu8Hj37Y";
    private static final String DEVICE_NAME = "SEED";
    private static final String AUTH_TOKEN = "version=2018-10-31&res=products%2FjHPu8Hj37Y%2Fdevices%2FSEED&et=1806203520&method=md5&sign=bpGUiITrW1%2Fa%2Bcp6GOEicg%3D%3D";

    // 硬编码的阈值
    private static final double TEMP_MIN = 25.0;
    private static final double TEMP_MAX = 40.0;
    private static final double HUMIDITY_MIN = 30.0;
    private static final double HUMIDITY_MAX = 70.0;
    private static final double LIGHT_MIN = 100.0;
    private static final double LIGHT_MAX = 800.0;

    private OkHttpClient client;
    private Handler handler = new Handler();
    
    // 【仅新增】弹窗冷却标记，防止3秒内重复弹出
    private boolean isDialogCooling = false;

    // UI 组件
    private TextView tvTemp, tvHumitidy, tvLight, tvWarning, tvLog;
    private CardView cardWarning;
    private NestedScrollView scrollLog;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        client = new OkHttpClient.Builder()
                .connectTimeout(10, TimeUnit.SECONDS)
                .readTimeout(10, TimeUnit.SECONDS)
                .build();

        initViews();
        setupListeners();
        startMonitoring();
    }

    private void initViews() {
        tvTemp = findViewById(R.id.tv_temp);
        tvHumitidy = findViewById(R.id.tv_humitidy);
        tvLight = findViewById(R.id.tv_light);
        tvWarning = findViewById(R.id.tv_warning);
        cardWarning = findViewById(R.id.card_warning);
        tvLog = findViewById(R.id.tv_log);
        scrollLog = findViewById(R.id.scroll_log);
    }

    private void setupListeners() {
        // btnSetThreshold.setOnClickListener(v -> {
        //     String thresholdStr = etThreshold.getText().toString().trim();
        //     if (!thresholdStr.isEmpty()) {
        //         lightThreshold = Double.parseDouble(thresholdStr);
        //         log("已设置光照阈值: " + lightThreshold);
        //     }
        // });

        // btnLightOn.setOnClickListener(v -> sendLEDCommand(true));
        // btnLightOff.setOnClickListener(v -> sendLEDCommand(false));
    }

    private void startMonitoring() {
        log("开始监测环境数据...");
        handler.post(monitoringTask);
    }

    private Runnable monitoringTask = new Runnable() {
        @Override
        public void run() {
            queryEnvironmentData();
            handler.postDelayed(this, 2000);
        }
    };

    private void queryEnvironmentData() {
        String url = "https://iot-api.heclouds.com/thingmodel/query-device-property?product_id="
                + PRODUCT_ID + "&device_name=" + DEVICE_NAME;

        Request request = new Request.Builder()
                .url(url)
                .get()
                .addHeader("Authorization", AUTH_TOKEN)
                .build();

        client.newCall(request).enqueue(new Callback() {
            @Override
            public void onFailure(Call call, IOException e) {
                log("查询失败: " + e.getMessage());
            }

            @Override
            public void onResponse(Call call, Response response) throws IOException {
                String body = response.body().string();
                if (response.isSuccessful()) {
                    parseAndUpdateData(body);
                }
            }
        });
    }

    private void parseAndUpdateData(String jsonStr) {
        try {
            JSONObject root = new JSONObject(jsonStr);
            if (root.optInt("code") == 0) {
                JSONArray data = root.optJSONArray("data");
                if (data != null) {
                    double temp = 0, humitidy = 0, light = 0;
                    for (int i = 0; i < data.length(); i++) {
                        JSONObject item = data.getJSONObject(i);
                        String id = item.optString("identifier");
                        String value = item.optString("value");

                        if ("temp".equals(id)) temp = Double.parseDouble(value);
                        else if ("humitidy".equals(id)) humitidy = Double.parseDouble(value);
                        else if ("light".equals(id)) light = Double.parseDouble(value);
                    }

                    final double fTemp = temp, fHumitidy = humitidy, fLight = light;
                    runOnUiThread(() -> updateUI(fTemp, fHumitidy, fLight));
                }
            }
        } catch (Exception e) {
            log("解析错误: " + e.getMessage());
        }
    }

    private void updateUI(double temp, double humitidy, double light) {
        tvTemp.setText(String.format("%.1f°C", temp));
        tvHumitidy.setText(String.format("%.1f%%", humitidy));
        tvLight.setText(String.format("%.0f lux", light));

        StringBuilder warnings = new StringBuilder();
        if (temp < TEMP_MIN || temp > TEMP_MAX) warnings.append("⚠️ 温度超出范围\n");
        if (humitidy < HUMIDITY_MIN || humitidy > HUMIDITY_MAX) warnings.append("⚠️ 湿度超出范围\n");
        if (light < LIGHT_MIN || light > LIGHT_MAX) warnings.append("⚠️ 光照超出范围\n");

        if (warnings.length() > 0) {
            tvWarning.setText(warnings.toString().trim());
            cardWarning.setVisibility(View.VISIBLE);
            
            // 【仅修改】每3秒才弹出一次弹窗
            if (!isDialogCooling) {
                showAlertDialog(warnings.toString().trim());
                isDialogCooling = true;
                // 3秒冷却时间
                handler.postDelayed(() -> isDialogCooling = false, 3000);
            }
        } else {
            cardWarning.setVisibility(View.GONE);
        }
    }

    private void showAlertDialog(String message) {
        new AlertDialog.Builder(this)
                .setTitle("环境警告")
                .setMessage(message)
                .setPositiveButton("确定", null)
                .show();
    }

    private void sendLEDCommand(boolean turnOn) {
        String url = "https://iot-api.heclouds.com/thingmodel/set-device-property";

        try {
            JSONObject json = new JSONObject();
            json.put("product_id", PRODUCT_ID);
            json.put("device_name", DEVICE_NAME);
            JSONObject params = new JSONObject();
            params.put("LED", turnOn);
            json.put("params", params);

            RequestBody body = RequestBody.create(json.toString(),
                    MediaType.parse("application/json; charset=utf-8"));

            Request request = new Request.Builder()
                    .url(url)
                    .post(body)
                    .addHeader("Authorization", AUTH_TOKEN)
                    .build();

            client.newCall(request).enqueue(new Callback() {
                @Override
                public void onFailure(Call call, IOException e) {
                    log("LED控制失败: " + e.getMessage());
                }

                @Override
                public void onResponse(Call call, Response response) throws IOException {
                    String result = response.body().string();
                    log("LED控制: " + (turnOn ? "开" : "关") + " - " + result);
                }
            });
        } catch (Exception e) {
            log("发送指令错误: " + e.getMessage());
        }
    }

    private void log(String message) {
        runOnUiThread(() -> {
            String time = new SimpleDateFormat("HH:mm:ss", Locale.getDefault()).format(new Date());
            tvLog.append("[" + time + "] " + message + "\n");
            scrollLog.post(() -> scrollLog.fullScroll(NestedScrollView.FOCUS_DOWN));
        });
    }

    @Override
    protected void onDestroy() {
        super.onDestroy();
        handler.removeCallbacks(monitoringTask);
    }
}