from flask import Flask, jsonify, send_file
from flask_cors import CORS
import serial
import threading
import json
import time

app = Flask(__name__)
CORS(app)

arduino = serial.Serial("COM7", 9600, timeout=1)

latest_data = {
    "occupied": False,
    "ina_available": False,
    "voltage": 0,
    "current": 0,
    "power": 0
}


def read_arduino():
    global latest_data
    time.sleep(2)                  
    arduino.reset_input_buffer()  

    while True:
        try:
            line = arduino.readline().decode(
                "utf-8", errors="ignore"
            ).strip()

            if line:
                data = json.loads(line)
                latest_data = data
                print("Received:", data)

        except json.JSONDecodeError:
            continue

        except Exception as e:
            print("Serial error:", e)
            time.sleep(1)


@app.route("/")
def home():
    return send_file("index.html")


@app.route("/api/data")
def get_data():
    return jsonify(latest_data)


if __name__ == "__main__":
    thread = threading.Thread(
        target=read_arduino,
        daemon=True)
    thread.start()

    app.run(host="0.0.0.0", port=5000, debug=False)