# meu_outro_script.py
from irrigacao_controller import acionar_registro, setup_mqtt_client, stop_mqtt_client
import time

# Opcional: Chama a função de setup para garantir que o cliente está pronto
# antes de usar as funções de acionamento.
if setup_mqtt_client():
    print("Sistema de irrigação pronto para uso.")
    
    # Exemplo de uso: aciona o registro 1
    print("Acionando Registro 1...")
    acionar_registro(1)
    
    time.sleep(15)  # Espera 15 segundos para a irrigação terminar

    # Exemplo de uso: aciona o registro 2
    print("Acionando Registro 2...")
    acionar_registro(2)

    time.sleep(15)  # Espera mais 15 segundos
    
    stop_mqtt_client()

