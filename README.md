# GridShield: Sistema de Resiliência Energética Baseado em Dados Orbitais

## 📋 Descrição do Projeto
O **GridShield** é uma solução de software preventiva de resiliência energética baseada em dados orbitais, alinhada à **ODS 9 da ONU** (Indústria, Inovação e Infraestrutura). A plataforma foi projetada para mitigar os impactos catastróficos de tempestades geomagnéticas severas (causadas por Ejeções de Massa Coronal - CMEs) nas redes elétricas terrestres.

Este repositório contém o protótipo de um **Edge Node** (Unidade de Controle de Subestação) desenvolvido utilizando a plataforma **Arduino Uno**.

> ⚠️ **Nota de Implementação Real vs. Simulação:** Para operar em um cenário 100% real, este sistema seria implementado utilizando um microcontrolador **ESP32**, que possui conectividade Wi-Fi nativa para realizar requisições diretas à API oficial de clima espacial da NASA/NOAA. Como o **Arduino Uno** exigido no escopo deste projeto não possui Wi-Fi embutido e os simuladores **Wokwi e Tinkercad não permitem a acoplagem de módulos ou shields de rede externos** para esta placa, a validação da lógica de borda foi realizada via simulação **HIL (Hardware-in-the-Loop)**. Utilizamos um potenciômetro para emular com precisão os dados dinâmicos que viriam dos satélites (Índice Kp planetário e velocidade do vento solar), sendo esta a única abordagem técnica viável dentro das restrições de hardware e software solicitadas.

---

## 🎯 Objetivo da Solução
Proteger transformadores de alta potência de subestações terrestres contra as Correntes Induzidas Geomagneticamente (GICs). Ao diagnosticar o risco com horas de antecedência, o sistema executa um plano de contingência cirúrgico: desenergizar temporariamente as linhas mapeadas como vulneráveis para que as GICs transitem pela infraestrutura passiva sem encontrar carga ativa, evitando sobrecargas térmicas, curtos-circuitos e explosões físicas de alto custo.

---

## 🛠️ Componentes Utilizados (Simulação Wokwi)
- **1x Arduino UNO** (Unidade de processamento de borda / Edge Node)
- **1x Display LCD 16x2 (I2C)** (Interface de telemetria para o operador)
- **1x Módulo Relé** (Simulador do disjuntor de isolamento de alta potência)
- **1x Potenciômetro** (Simulador analógico do sensor de dados do satélite - Índice Kp de 0 a 9)
- **1x LED Verde** (Indicador de estabilidade magnética do Grid)
- **1x LED Vermelho** (Indicador de pré-alerta e emergência geomagnética)
- **1x Buzzer** (Alarme sonoro industrial para o modo crítico)
- **2x Resistores de 220 Ohms** (Proteção contra sobrecarga nos LEDs)

---

## ⚙️ Explicação do Funcionamento (Arquitetura de 3 Estágios)
O sistema opera através de uma máquina de estados dividida em três níveis de atenção processados em tempo real (utilizando controle de tempo assíncrono via `millis()` para evitar o travamento de leitura do hardware):

1. **Estágio 1 - Modo Estático Seguro (Kp de 0 a 4):** O campo geomagnético está estável. O LED Verde permanece aceso fixo, o LED Vermelho fica totalmente apagado, o Relé está fechado (Grid energizado) e o LCD exibe a velocidade do vento solar e `Grid:OK`.
2. **Estágio 2 - Modo Pré-Alerta Gradual (Kp 5 e 6):** Instabilidade solar detectada. O LED Verde continua aceso e o Relé permanece ativo. No entanto, o **LED Vermelho começa a piscar de forma gradual e proporcional**: no Kp 5, o pisca é lento (intervalo de 400ms); no Kp 6, o risco aumenta e o LED pisca de forma acelerada (150ms), avisando visualmente o operador sobre a aproximação rápida de uma CME.
3. **Estágio 3 - Modo Crítico (Kp >= 7):** Tempestade Geomagnética Severa/Extrema detectada. O LED Verde apaga, o **LED Vermelho torna-se estático (aceso fixo)** para evitar lags visuais, o Buzzer emite um alarme sonoro contínuo e o **Relé abre imediatamente**, isolando os transformadores antes do impacto das GICs na crosta terrestre. O LCD exibe o alerta de isolamento e o nível exato do Kp crítico.

Após a estabilização do índice Kp captado pela telemetria satelital, o software gerencia de forma autônoma o religamento seguro e cadenciado do grid.

---

## 🔌 Estrutura do Circuito e Conexões
- **Display LCD I2C:** SDA no Pino A4 | SCL no Pino A5 | VCC em 5V | GND no GND.
- **Potenciômetro:** Sinal no Pino Analógico A0 | Extremidades no 5V e GND.
- **Módulo Relé:** Pino de Sinal no Pino Digital 7 | VCC no 5V | GND no GND.
- **LED Verde:** Pino Digital 5 (Via resistor de 220 ohms para o GND).
- **LED Vermelho:** Pino Digital 6 (Via resistor de 220 ohms para o GND).
- **Buzzer:** Pino Digital 8 | Terminal negativo no GND.

---

## 🚀 Instruções de Execução
1. Acesse o link público da simulação no Wokwi: **https://wokwi.com/projects/466310166308476929**
2. Clique no botão de **Iniciar Simulação (Play)**.
3. Gire o potenciômetro para alterar o Índice Kp e observe a transição dinâmica e visual entre os modos Seguro (estático verde), Pré-Alerta (vermelho piscando gradualmente) e Isolamento Crítico (relé desarmado, alarme sonoro e vermelho fixo).

---

## 👥 Integrantes do Grupo
- **Felipe Ilek** - RM: 571322
- **Marcos Vinicius** - RM: 569366
- **Michel Hanada** - RM: 571987
