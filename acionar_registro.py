import os
import paho.mqtt.client as mqtt
from dotenv import load_dotenv

# Carrega as variáveis de ambiente do arquivo .env
load_dotenv()

# Configurações do Broker MQTT
broker_address = os.getenv("MQTT_BROKER_ADDRESS")
port = int(os.getenv("MQTT_PORT"))
mqtt_user = os.getenv("MQTT_USER")
mqtt_pass = os.getenv("MQTT_PASSWORD")
topic_comando = os.getenv("MQTT_TOPIC_COMANDO")
topic_status = os.getenv("MQTT_TOPIC_STATUS")

# Cliente MQTT global
client = None
is_connected = False

# Funções de callback para o MQTT
def on_connect(client, userdata, flags, rc):
    global is_connected
    if rc == 0:
        print("Conectado ao Broker MQTT na nuvem!")
        client.subscribe(topic_status)
        is_connected = True
    else:
        print(f"Falha na conexão. Código de resultado: {rc}")
        is_connected = False

def on_message(client, userdata, msg):
    print(f"Mensagem recebida do NodeMCU no tópico {msg.topic}: {msg.payload.decode()}")

def setup_mqtt_client():
    """Configura e conecta o cliente MQTT."""
    global client
    client = mqtt.Client()
    client.username_pw_set(mqtt_user, mqtt_pass)
    client.on_connect = on_connect
    client.on_message = on_message

    try:
        client.connect(broker_address, port, 60)
        client.loop_start()
        print("Cliente MQTT configurado e em execução.")
        return True
    except Exception as e:
        print(f"Erro ao conectar ou configurar o cliente MQTT: {e}")
        return False

def acionar_registro(numero_registro):
    """
    Função orquestradora para acionar um registro de irrigação.
    Pode ser chamada de outro script.
    """
    global client, is_connected
    if not is_connected or client is None:
        print("Erro: Cliente MQTT não está conectado. Tentando reconectar...")
        if not setup_mqtt_client():
            print("Falha ao reconectar. Abortando.")
            return

    if numero_registro not in [1, 2]:
        print("Número de registro inválido. Use 1 ou 2.")
        return

    comando = f"REGISTRO{numero_registro}"
    print(f"Publicando comando para acionar o Registro {numero_registro}...")
    client.publish(topic_comando, comando)

def stop_mqtt_client():
    """Encerra a conexão MQTT."""
    global client
    if client:
        client.loop_stop()
        client.disconnect()
        print("Cliente MQTT desconectado.")

if __name__ == "__main__":
    if setup_mqtt_client():
        try:
            while True:
                cmd = input("Digite o número do registro para acionar (1 ou 2) ou 'sair' para encerrar: ")
                if cmd.lower() == 'sair':
                    break
                
                try:
                    registro = int(cmd)
                    acionar_registro(registro)
                except ValueError:
                    print("Entrada inválida. Digite 1, 2 ou 'sair'.")
        except KeyboardInterrupt:
            print("\nDesconectando...")
        finally:
            stop_mqtt_client()

