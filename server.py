from flask import Flask, request, jsonify
import numpy as np
import time
import os

app = Flask(__name__)

# ================== CONFIG ==================
BATCH_SIZE = 10
LOG_FILE = "training_log.csv"

# ================== STATE ===================
buffer = []

weights = {
    "mean": 0.0,
    "std": 1.0,
    "last_update": time.time()
}

# ================== HELPERS =================
def init_log():
    if not os.path.exists(LOG_FILE):
        with open(LOG_FILE, "w") as f:
            f.write("timestamp,mean,std\n")

# ================== ROUTES ==================
@app.route("/telemetry", methods=["POST"])
def telemetry():
    global buffer, weights

    data = request.get_json(silent=True)
    if not data or "value" not in data:
        return jsonify({"error": "No value field"}), 400

    try:
        value = float(data["value"])
    except ValueError:
        return jsonify({"error": "Invalid value"}), 400

    buffer.append(value)
    print("Received:", value, "Buffer size:", len(buffer), flush=True)

    # Batch processing
    if len(buffer) >= BATCH_SIZE:
        batch = np.array(buffer)
        buffer.clear()

        weights["mean"] = float(batch.mean())
        weights["std"] = float(batch.std() + 1e-6)
        weights["last_update"] = time.time()

        # Log training history
        with open(LOG_FILE, "a") as f:
            f.write(f"{weights['last_update']},{weights['mean']},{weights['std']}\n")

        print("Model updated:", weights, flush=True)

    return jsonify({"status": "received"})

@app.route("/weights", methods=["GET"])
def get_weights():
    return jsonify(weights)

# ================== MAIN ====================
if __name__ == "__main__":
    init_log()
    print("Starting Edge-Cloud Server...")
    print("Listening on 0.0.0.0:5000")
    app.run(host="0.0.0.0", port=5000)
