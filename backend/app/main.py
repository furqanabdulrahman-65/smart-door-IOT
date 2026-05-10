from fastapi import FastAPI, HTTPException
from fastapi.middleware.cors import CORSMiddleware
import paho.mqtt.client as mqtt
from pydantic import BaseModel
import threading

app = FastAPI(title="Smart Door API")

# Allow CORS for frontend
app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

MQTT_BROKER = "broker.hivemq.com"
MQTT_PORT = 1883
COMMAND_TOPIC = "smartdoor/command"
STATUS_TOPIC = "smartdoor/status"
SENSOR_TOPIC = "smartdoor/sensor"

door_state = {
    "status": "LOCKED",
    "sensor": "CLOSED"
}

def on_connect(client, userdata, flags, rc):
    print(f"Connected to MQTT broker with result code {rc}")
    client.subscribe(STATUS_TOPIC)
    client.subscribe(SENSOR_TOPIC)

def on_message(client, userdata, msg):
    payload = msg.payload.decode()
    print(f"Received message '{payload}' on topic '{msg.topic}'")
    if msg.topic == STATUS_TOPIC:
        door_state["status"] = payload
    elif msg.topic == SENSOR_TOPIC:
        door_state["sensor"] = payload

mqtt_client = mqtt.Client()
mqtt_client.on_connect = on_connect
mqtt_client.on_message = on_message

def start_mqtt():
    mqtt_client.connect(MQTT_BROKER, MQTT_PORT, 60)
    mqtt_client.loop_forever()

# Start MQTT in a background thread
thread = threading.Thread(target=start_mqtt, daemon=True)
thread.start()

class Command(BaseModel):
    action: str

@app.get("/api/status")
def get_status():
    return door_state

@app.post("/api/command")
def send_command(cmd: Command):
    if cmd.action not in ["LOCK", "UNLOCK"]:
        raise HTTPException(status_code=400, detail="Invalid action")
    
    mqtt_client.publish(COMMAND_TOPIC, cmd.action)
    return {"message": f"Command {cmd.action} sent successfully"}

if __name__ == "__main__":
    import uvicorn
    uvicorn.run(app, host="0.0.0.0", port=8000)
