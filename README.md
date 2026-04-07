# 🔫 ESP32 Airsoft Robot Car
---

## 📝 Description
I built a Airsoft robot car, controlled via a webserver using an ESP32!
* Its built for fun as a toy
* Its ment for DIY hobbiest
* Features:
    * drive forward/backwards
    * turn left/right
    * fire gun from phone
    * tilt gun
    * switch gun between semi/full-auto fron phone



---

## 🧩 Components
Heres the list of components used with the Amazon link

| Component | Description | Link |
| :--- | :--- | :--- |
| **Microcontroller** | ESP32 C3 | https://www.mouser.at/ProductDetail/Espressif-Systems/ESP32-DEVKITM-1?qs=81r%252BiQLm7BSCdo5emILkwQ%3D%3D&mgh=1&vip=1&utm_id=20603843967&utm_source=google&utm_medium=cpc&utm_marketing_tactic=emeacorp&gad_source=1&gad_campaignid=20603845185&gbraid=0AAAAADn_wf2C3IKDPJSwxY7IRTTefvkPo&gclid=Cj0KCQjws83OBhD4ARIsACblj1-BwTE1LLncoeIqVIDiSc3jwhx815PRpVVt6D1J66ijlbQIpsd_KSIaAstkEALw_wcB |
| **Motors** | 4x TT DC Motors | https://www.amazon.de/dp/B0FT3DSK82?ref=ppx_yo2ov_dt_b_fed_asin_title |
| **Motor drivers** | 2x L298N | https://www.amazon.de/dp/B0C84VLLC9?ref=ppx_yo2ov_dt_b_fed_asin_title |
| **Servo** |  MG996R Servo | https://www.amazon.de/dp/B07H87592P?ref=ppx_yo2ov_dt_b_fed_asin_title |
| **Battery** |  2S Li-ion Battery 8,4V | https://www.amazon.de/dp/B07H87592P?ref=ppx_yo2ov_dt_b_fed_asin_title](https://www.amazon.de/dp/B09V7HQYSZ?ref=ppx_yo2ov_dt_b_fed_asin_title |
| **Gun trigger** | JQC-3FF-S-Z 5V relay module | https://www.otronic.nl/de/relaismodul-5v-low-140568439.html |
| **Airsoft Gun** | Walther P99 DAO AEG | https://www.amazon.de/dp/B00486B0RO?ref=ppx_yo2ov_dt_b_fed_asin_title&th=1 |
| **Breadboard** | Standard SYB-46 Breadboard | https://www.amazon.de/-/en/SYB-46-Point-Solderless-Test-Bored/dp/B0FZ31HVY8/ref=sr_1_1?crid=H2CUU0A6TFG3&dib=eyJ2IjoiMSJ9.-uuxyRZ2lZnIl6Pf6eILA0ZxDDT6R_LBFEJlZGmdsc251eHBP_-4absqmsZ1m0uO1rQ8Z2l_v6o7sED1LVjSsTWvWshdpWbxbEbX8FyOu7qCtOwtCZJyd59kqF9Rfv2WE1kh-h8Tj9gFsh1DAgOLc7mZepV83RWCHAytwIJHyEhqV2KpfM39TL54nBbR32O58HayD2p_ZJ-RvpxpSaxtwjTCgjzZ0OVe1Kq8t4brX9CPzZdFKdmdloEIwltteAtOYqXiByqn6P7SBy6LGPT-M9EXMCRhRSoM05Ry5IjN7DU.VvI1A-EAlbQxP3p_LRlTL_dJOS_3b3jKXbFSeNThwUw&dib_tag=se&keywords=SYB-46+breadboard&qid=1775543584&s=industrial&sprefix=syb-46+breadboard%2Cindustrial%2C101&sr=1-1 |
| **Wires** | Standard jumper wires | https://www.amazon.de/dp/B01EV70C78?ref=ppx_yo2ov_dt_b_fed_asin_title |
| **Car body & Airsoft holder** | 3D Printed Parts | Link follows |
---

## 🛠️ Build Guide
Use your fucking brain, here is just what is connected to what

### Motor Drivers
Connected to:
* 4 GIPO PINS
* Battery common VCC
* Common GND
* the 5V of one of the Motor drivers is connected to esp 5V pin 

### Servo
Connected to:
* 1 GIPO PIN
* Battery common VCC
* Common GND

### Relay
Connected to:
* 1 GIPO PINS
* ESP32 5V Pin
* Common GND
* Airsoft trigger pins connected to COM and NO (Normaly opened)
  
### Code installation
1. **Clone the repository**
   ```bash
   git clone https://github.com/Johannes099/ESP32-Airsoft-Robot
