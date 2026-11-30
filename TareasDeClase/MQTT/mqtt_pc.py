import paho.mqtt.client as mqtt

BROKER = "172.20.10.7"    
TOPIC = "ubicua"
CLIENT= "carmen-pc"

def on_connect(client, userdata, flags, rc, *args):
    print("Conectado, código:", rc)
    client.subscribe(TOPIC, qos=2)
    client.publish(TOPIC, "hey desde el PC!")

def on_message(client, userdata, message):
    print("------------------------------")
    print("topic:", message.topic)
    print("payload:", message.payload.decode())
    print("qos:", message.qos)

try:
    client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2,
                         client_id=CLIENT, clean_session=False)
except AttributeError:
    client = mqtt.Client(client_id="CLIENT", clean_session=False)

client.on_connect = on_connect
client.on_message = on_message

client.connect(BROKER, 1883, keepalive=60)
client.loop_forever()