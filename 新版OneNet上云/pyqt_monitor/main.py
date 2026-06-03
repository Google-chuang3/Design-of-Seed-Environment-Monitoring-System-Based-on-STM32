import sys
import json
from PyQt5.QtWidgets import QApplication
from api.onenet_api import OneNetAPI
from ui.main_window import MainWindow


def load_config():
    with open("config.json", "r", encoding="utf-8") as f:
        return json.load(f)


def main():
    config = load_config()
    
    api = OneNetAPI(
        product_id=config["onenet"]["product_id"],
        device_name=config["onenet"]["device_name"],
        api_key=config["onenet"]["api_key"],
        api_url=config["onenet"]["api_url"]
    )
    
    app = QApplication(sys.argv)
    window = MainWindow(api, config)
    window.show()
    sys.exit(app.exec_())


if __name__ == "__main__":
    main()
