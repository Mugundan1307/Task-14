# Task-14 Edge Cloud Loop

```
hostname -I
```
Make sure to note the IP address

1. Install packages
```
sudo apt install -y python3 python3-pip python3-venv
```

2. Create a project folder
```
mkdir -p ~/edge_cloud_loop
cd ~/edge_cloud_loop
```

3. Create a venv
```
python3 -m venv venv
source venv/bin/activate
```

4. Install python libraries
```
pip install flask numpy requests
```
Verify the installation
```
pip list
```

5. Create a pi telemetry server
```
nano server.py
```
Run server.py
```
python server.py
```
Output: Running on http://0.0.0.0:5000

6. Send test data
```
curl -X POST http://localhost:5000/telemetry \
-H "Content-Type: application/json" \
-d '{"value": 42}'
```
Output: {"status":"received"}

7. Get weights
```
curl http://localhost:5000/weights
```
Output: {"mean":0.0,"std":1.0,"last_update":...}

8. M5core2 Telem code
Open the "Task14.ino" in the Arduino IDE. Compile it and then Upload the code in to the M5core2

