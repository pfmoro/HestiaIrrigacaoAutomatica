
# Héstia - Projeto de Irrigação de Jardim Remota (IoT)

## 🌿 Introdução

Este projeto visa criar um sistema de irrigação de jardim automatizado e controlado remotamente. Utilizando um microcontrolador com Wi-Fi, servomotores e sensores, é possível acionar a irrigação de forma independente em duas áreas do jardim, garantindo que a bomba só funcione quando houver água no reservatório e por um tempo predefinido. O controle é feito através de uma aplicação Python que se comunica com o microcontrolador via protocolo MQTT.

## 📁 Estrutura do Repositório

Este repositório contém os arquivos essenciais para a implementação completa do projeto.

-   **`ControleRegistros.ino`**: O firmware para o microcontrolador **NodeMCU (ESP8266)**. Ele gerencia a lógica de controle dos servomotores, monitora os sensores e se comunica com o broker MQTT para receber comandos e enviar status.
-   **`irrigacao_controller.py`**: O script Python principal da aplicação de controle. Ele se conecta ao broker MQTT, publica os comandos para o NodeMCU e escuta por mensagens de status. Inclui a função `acionar_registro`, que pode ser importada e utilizada em outros scripts.
-   **`ExemploAcionamento.py`**: Um script de exemplo que demonstra como importar e usar a função `acionar_registro` para controlar a irrigação.
-   **`.env`**: Arquivo de variáveis de ambiente. Contém as credenciais e endereços do broker MQTT, mantendo as informações sensíveis seguras e separadas do código.

## 📡 Protocolo MQTT

O projeto utiliza o protocolo **MQTT (Message Queuing Telemetry Transport)** para a comunicação entre a aplicação Python e o NodeMCU. O MQTT é ideal para projetos de IoT devido à sua leveza, eficiência e modelo de comunicação "publicar-assinar" (publish-subscribe).

-   **Recomendação de Provedor:** Para um broker MQTT na nuvem, que oferece acesso remoto e elimina a necessidade de um IP fixo, recomendamos o **HiveMQ Cloud**. Ele possui um plano gratuito que é perfeito para este projeto.
    -   Link: [https://www.hivemq.com/cloud/](https://www.hivemq.com/cloud/)

---

## 📝 Lista de Materiais

-   **Microcontrolador:** NodeMCU ESP8266
-   **Servomotores:** 2x Servomotor MG995
-   **Sensores de Posição:** 4x Sensores de Efeito Hall (ex: 3144 ou KY-003)
-   **Sensores de Nível de Água:** 1x Sensor de Contato
-   **Relé:** 1x Módulo Relé de 1 Canal, 5V e 10A com optoacoplador
-   **Bomba:** 1x Bomba de aquário 110V
-   **Registros:** 2x Registros de PVC 3/4 (25 mm)
-   **Fonte de Alimentação Externa:** Fonte de 5V com no mínimo 5A, para alimentar os servomotores.
-   **Cabos e Conectores:** Fios de conexão, adaptadores para a fonte de 5V (P4 para borne de parafuso, por exemplo) e uma caixa de passagem plástica para a fiação de 110V.

---

## 🛠️ Instruções de Montagem

A montagem deste projeto envolve a parte mecânica e a eletrônica, com foco em segurança e confiabilidade.

1.  **Pinagem e Conexão:**
    -   Conecte todos os componentes ao NodeMCU seguindo a pinagem do arquivo `ControleRegistros.ino`.
    -   **Servomotores:** Os fios de sinal vão para os pinos **D5** e **D6**. Os fios de alimentação (VCC e GND) devem ser conectados à **fonte de 5V externa**.
    -   **Sensores Hall:** Conecte o pino de sinal de cada sensor aos pinos **D1**, **D2**, **D3** e **D4**.
    -   **Relé:** O pino de sinal **IN** vai para o pino **D7**.
    -   **Sensor de Água:** O pino de sinal vai para o pino **A0**.
    -   **Atenção:** Garanta que o **GND da fonte externa esteja conectado ao GND do NodeMCU** para um aterramento comum.

2.  **Montagem Mecânica e Acoplamento:**
    -   O acoplamento do servomotor aos registros e a fixação dos sensores Hall podem ser feitos utilizando peças impressas em 3D.
    -   **Créditos ao autor:** As peças em `.stl` e o conceito de acoplamento são autoria do **Marlon Nardi**, autor de um projeto similar. O vídeo de referência pode ser encontrado neste link: `https://youtu.be/F32Nu3cxYkc?si=uZBFL2vbOtFgg9YQ`.

3.  **Conexão Segura da Bomba (110V) via Relé:**
    -   **AVISO DE SEGURANÇA:** Trabalhar com 110V é perigoso. Desligue a bomba e a rede elétrica antes de qualquer conexão.
    -   **Processo de Criação do Cabo de Extensão Controlado:**
        1.  Com um cabo de extensão desligado, seccione o cabo principal.
        2.  Remova o isolamento externo e identifique o fio **fase** (geralmente marrom ou preto).
        3.  Corte o fio fase e conecte uma ponta ao pino **Comum (C)** do relé e a outra ao pino **Normalmente Aberto (NA)**.
        4.  O fio **neutro** (geralmente azul) deve ser conectado diretamente, sem passar pelo relé.
    -   **Proteção:** **Instale o relé e todas as conexões de alta tensão dentro de uma caixa de passagem plástica** para prevenir acidentes.

---

## 💡 Funcionamento dos Sensores

Os sensores são a "visão" do sistema, fornecendo informações cruciais para o funcionamento seguro e confiável do projeto.

### **Sensores de Efeito Hall**

* **Propriedades:** São sensores eletrônicos que respondem à presença de um campo magnético. Quando um ímã se aproxima, eles alteram seu estado de saída (de `HIGH` para `LOW` ou vice-versa).
* **Função no Projeto:** Atuam como **chaves de feedback de posição**. Para cada registro, um sensor confirma a posição **aberta** e outro a posição **fechada**. Isso é vital para garantir que a bomba só seja acionada quando o registro estiver totalmente aberto e para confirmar o fechamento correto, evitando vazamentos.

### **Sensor de Nível de Água (Contato)**

* **Propriedades:** Consiste em hastes condutoras que medem a resistividade da água. Uma leitura alta indica que não há água, e uma leitura baixa indica a presença dela.
* **Função no Projeto:** Serve como uma **chave de segurança primária**. Impede que a bomba de aquário, que não foi projetada para operar "a seco", seja ligada sem água no reservatório, prevenindo danos ao equipamento. A lógica do NodeMCU só prossegue com a irrigação se este sensor confirmar a disponibilidade de água.
