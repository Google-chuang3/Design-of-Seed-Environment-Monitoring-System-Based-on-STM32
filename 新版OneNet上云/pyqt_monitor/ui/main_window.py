from PyQt5.QtWidgets import (QMainWindow, QWidget, QVBoxLayout, QHBoxLayout, 
                             QLabel, QPushButton, QFrame)
from PyQt5.QtCore import QTimer, Qt
from PyQt5.QtGui import QFont
from datetime import datetime


class DataCard(QFrame):
    """数据显示卡片"""
    def __init__(self, title, unit, icon):
        super().__init__()
        self.setFrameStyle(QFrame.Box | QFrame.Raised)
        self.setLineWidth(2)
        
        layout = QVBoxLayout()
        
        title_label = QLabel(f"{icon} {title}")
        title_label.setFont(QFont("Arial", 12, QFont.Bold))
        title_label.setAlignment(Qt.AlignCenter)
        
        self.value_label = QLabel("--")
        self.value_label.setFont(QFont("Arial", 32, QFont.Bold))
        self.value_label.setAlignment(Qt.AlignCenter)
        
        unit_label = QLabel(unit)
        unit_label.setFont(QFont("Arial", 10))
        unit_label.setAlignment(Qt.AlignCenter)
        
        layout.addWidget(title_label)
        layout.addWidget(self.value_label)
        layout.addWidget(unit_label)
        self.setLayout(layout)
    
    def update_value(self, value):
        self.value_label.setText(str(value))


class MainWindow(QMainWindow):
    def __init__(self, api, config):
        super().__init__()
        self.api = api
        self.config = config
        self.init_ui()
        self.setup_timer()
        
    def init_ui(self):
        self.setWindowTitle(self.config["ui"]["window_title"])
        self.setGeometry(100, 100, 800, 400)
        
        central_widget = QWidget()
        self.setCentralWidget(central_widget)
        main_layout = QVBoxLayout()
        
        # 数据卡片
        cards_layout = QHBoxLayout()
        self.temp_card = DataCard("温度", "°C", "🌡️")
        self.humid_card = DataCard("土壤湿度", "%", "💧")
        self.light_card = DataCard("光照", "lx", "☀️")
        
        cards_layout.addWidget(self.temp_card)
        cards_layout.addWidget(self.humid_card)
        cards_layout.addWidget(self.light_card)
        
        # 状态栏
        status_layout = QHBoxLayout()
        self.status_label = QLabel("设备状态: --")
        self.time_label = QLabel("最后更新: --")
        status_layout.addWidget(self.status_label)
        status_layout.addStretch()
        status_layout.addWidget(self.time_label)
        
        # 按钮
        btn_layout = QHBoxLayout()
        self.refresh_btn = QPushButton("刷新数据")
        self.refresh_btn.clicked.connect(self.refresh_data)
        btn_layout.addWidget(self.refresh_btn)
        btn_layout.addStretch()
        
        main_layout.addLayout(cards_layout)
        main_layout.addLayout(status_layout)
        main_layout.addLayout(btn_layout)
        central_widget.setLayout(main_layout)
        
    def setup_timer(self):
        self.timer = QTimer()
        self.timer.timeout.connect(self.refresh_data)
        self.timer.start(self.config["ui"]["refresh_interval"])
        self.refresh_data()
        
    def refresh_data(self):
        data = self.api.get_device_data()
        
        if "error" in data:
            self.status_label.setText(f"错误: {data['error']}")
        else:
            self.temp_card.update_value(f"{data['temp']:.1f}")
            self.humid_card.update_value(data['humitidy'])
            self.light_card.update_value(data['light'])
            self.status_label.setText(f"设备状态: ● {data['status']}")
            self.time_label.setText(f"最后更新: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}")
