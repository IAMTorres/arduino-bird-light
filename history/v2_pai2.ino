#include <Wire.h>
#include <DS1302.h>
#include <LiquidCrystal_I2C.h>
#include <EEPROM.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int tLAddress = 0;            // Endereço na EEPROM para tL
const int tDAddress = sizeof(Time); // Endereço na EEPROM para tD

const int RST = 5; // Chip Enable
const int DAT = 6; // Input/Output
const int CLK = 7; // Serial Clock
bool loading=false;
const int BIP = 10;

const int Bt1 = 11;
const int Bt2 = 12;
float pwmValue = 0;
int motor1pin1 = 2;
int motor1pin2 = 3;

const int tempoEspera = 5000; // 5 segundos em milissegundos
bool botaoPressionado = false;
unsigned long inicioTempo;

DS1302 rtc(RST, DAT, CLK);
Time t(2023, 9, 16, 13, 20, 0, 7); // Inicialize t com um valor inicial
Time tL = Time(0, 0, 0, 0, 0, 0, 0);
Time tD = Time(0, 0, 0, 0, 0, 0, 0);

unsigned long startTime = 0;
bool delayInProgress = false;

byte customChar[8] = {
    0b00100,
    0b01010,
    0b00100,
    0b11111,
    0b00100,
    0b00100,
    0b01010,
    0b10001
};
void setup()
{
    Time currentTime = rtc.time();

    Serial.begin(9600);
    lcd.init();
    lcd.begin(16, 2);
    lcd.backlight();

    digitalWrite(motor1pin1, HIGH);
    digitalWrite(motor1pin2, LOW);

    rtc.halt(false);
    rtc.writeProtect(false);
    analogWrite(9, 255); // ENA pin

    pinMode(Bt1, INPUT_PULLUP);
    pinMode(Bt2, INPUT_PULLUP);
    pinMode(motor1pin1, OUTPUT);
    pinMode(motor1pin2, OUTPUT);
    pinMode(9, OUTPUT);
    analogWrite(9, 0);
    lcd.setCursor(0, 0);
    lcd.print("1-Mostra Hora");
    lcd.setCursor(0, 1);
    lcd.print("2-Conf Hora ");
    rtc.writeProtect(false); // Enable write access to DS1302
    rtc.halt(false);         // Enable DS1302 oscillator
    rtc.time(t);
    tL = readTLFromEEPROM();
    tD = readTDFromEEPROM();  Serial.print("Desligar - Hora ");
Serial.print(tD.hr);
Serial.print(":");
Serial.print(tD.min);
Serial.print("    Liga - Hora ");
Serial.print(tL.hr);
Serial.print(":");
Serial.println(tL.min);
}

void loop()
{

    if(loading==true){

    lcd.createChar(0, customChar);
    lcd.setCursor(0, 0);
        lcd.print("1-Mostra Hora ");
    lcd.write((uint8_t)0);
    
    }else{         
 lcd.setCursor(0, 0);
    lcd.print("1-Mostra Hora");}

    lcd.setCursor(0, 1);
    lcd.print("2-Conf Hora ");
    inicioTempo = millis();
    bool configuracaoConcluidaHR = false; // Flag para indicar se a configuração está concluída

    if (digitalRead(Bt1) == LOW)
    {
        lcd.clear();
        mostraDataHora();

        while (!configuracaoConcluidaHR)
        {
            mostraDataHora();

            if (digitalRead(Bt2) == LOW)
            {

                inicioTempo = millis();

                t.min++;
                if (t.min >= 60)
                {
                    t.min = 0;
                    t.hr++;
                    if (t.hr >= 24)
                    {
                        t.hr = 0;
                    }
                    rtc.time(t); // Define a nova hora no chip
                    lcd.clear();
                }
                rtc.time(t); // Define a nova hora no chip
            }
            if (millis() - inicioTempo >= tempoEspera)
            {
                configuracaoConcluidaHR = true;
                lcd.clear();
                // Configuração concluída, saia do loop
                break;
                // Saia do loop após 5 segundos
            }
        }
    }

    if (digitalRead(Bt2) == LOW)
    {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("1-Conf Ligar");
        lcd.setCursor(0, 1);
        lcd.print("2-Conf Desl");
        bool configuracaoConcluida = false; // Flag para indicar se a configuração está concluída

        while (!configuracaoConcluida)
        {

            if (digitalRead(Bt1) == LOW)
            {
                tL = readTLFromEEPROM();

                inicioTempo = millis();
                lcd.clear();
                lcd.setCursor(0, 0);
                lcd.print("Ligar H:");
                lcd.print(tL.hr);
                lcd.setCursor(0, 1);
                lcd.print("        M:");
                lcd.print(tL.min);
                // Aumentar os minutos
                tL.min++;
                if (tL.min >= 60)
                {
                    tL.min = 0;
                    tL.hr++;
                    if (tL.hr >= 24)
                    {
                        tL.hr = 0;
                    }
                    lcd.clear();
                    lcd.setCursor(0, 0);
                    lcd.print("H:");
                    lcd.print(tL.hr);
                    lcd.setCursor(0, 1);
                    lcd.print("M:");
                    lcd.print(tL.min);
                }
                saveTLToEEPROM(tL);
            }
            if (digitalRead(Bt2) == LOW)
            {
                tD = readTDFromEEPROM();

                inicioTempo = millis();
                lcd.clear();
                lcd.setCursor(0, 0);
                lcd.print("Desligar H:");
                lcd.print(tD.hr);
                lcd.setCursor(0, 1);
                lcd.print("        M:");
                lcd.print(tD.min);
                // Aumentar os minutos
                tD.min++;
                if (tD.min >= 60)
                {
                    tD.min = 0;
                    tD.hr++;
                    if (tD.hr >= 24)
                    {
                        tD.hr = 0;
                    }
                    lcd.clear();
                    lcd.setCursor(0, 0);
                    lcd.print("H:");
                    lcd.print(tD.hr);
                    lcd.setCursor(0, 1);
                    lcd.print("M:");
                    lcd.print(tD.min);
                }
                saveTDToEEPROM(tD);
            }
            if (millis() - inicioTempo >= tempoEspera)
            {
                configuracaoConcluida = true;
                lcd.clear();
                // Configuração concluída, saia do loop
                break; // Saia do loop após 5 segundos
            }
        }
    }
////////////////////////////////////////////
Time currentTime = rtc.time();

   // Verifica se é hora de ligar
    if (shouldTurnOn(currentTime)) {
         analogWrite(9, 255);

    } else if (shouldTurnOff(currentTime)) {
        // Desliga o dispositivo
               analogWrite(9, 0);

    }






}


void mostraDataHora()
{
    Time currentTime = rtc.time();
    const String diaS = diaSemana(currentTime.day);

    char data[17];
    snprintf(data, sizeof(data), "%02d-%02d-%04d (%s)", currentTime.date, currentTime.mon, currentTime.yr, diaS.c_str());
    char hora[9];
    snprintf(hora, sizeof(hora), "%02d:%02d:%02d", currentTime.hr, currentTime.min, currentTime.sec);

    lcd.setCursor(0, 0);
    lcd.print(data);
    lcd.setCursor(0, 1);
    lcd.print(hora);
/*    Serial.println(data);
    Serial.println(hora);*/
}

String diaSemana(const int dia)
{
    switch (dia)
    {
    case 1:
        return "DOM";
    case 2:
        return "SEG";
    case 3:
        return "TER";
    case 4:
        return "QUA";
    case 5:
        return "QUI";
    case 6:
        return "SEX";
    case 7:
        return "SAB";
    }
}

void saveTLToEEPROM(Time tL)
{
    EEPROM.put(tLAddress, tL);
}

Time readTLFromEEPROM()
{
    Time tL(0, 0, 0, 0, 0, 0, 0); // Initialize with default values
    EEPROM.get(tLAddress, tL);
    return tL;
}
void saveTDToEEPROM(Time tD)
{
    EEPROM.put(tDAddress, tD);
}
Time readTDFromEEPROM()
{
    Time tD(0, 0, 0, 0, 0, 0, 0); // Initialize with default values
    EEPROM.get(tDAddress, tD);
    return tD;
}
bool shouldTurnOn(Time currentTime) {
    // Check if it's time to turn on (between tL and tD)
    if (tL.hr < tD.hr || (tL.hr == tD.hr && tL.min <= tD.min)) {
        return (currentTime.hr > tL.hr || (currentTime.hr == tL.hr && currentTime.min >= tL.min)) &&
               (currentTime.hr < tD.hr || (currentTime.hr == tD.hr && currentTime.min < tD.min));
    } else {
        // Special case: tL is later than tD (e.g., turn on at 20:00, turn off at 02:00)
        return !shouldTurnOff(currentTime);
    }
}

bool shouldTurnOff(Time currentTime) {
 if (tL.hr < tD.hr || (tL.hr == tD.hr && tL.min <= tD.min)) {
        if (currentTime.hr > tD.hr || (currentTime.hr == tD.hr && currentTime.min >= tD.min)) {
            // The device should turn off at tD, start the gradual dimming process
            Serial.println("Starting dimming process...");
            unsigned long elapsedTime = millis() - startTime;

            if (elapsedTime < 3600000) {  // 1 hour in milliseconds
                // Gradually reduce the light intensity over time
                int dimmingLevel = map(elapsedTime, 0, 3600000, 255, 0);  // Map the time to the intensity (255 to 0)
                analogWrite(9, dimmingLevel);  // Adjust the intensity
                Serial.print("Dimming level: ");
                Serial.println(dimmingLevel);
                loading=true;
                return false;  // Keep the device on during the dimming process
            } else {
              loading=false;
                // The 2-hour dimming process is complete, keep the device off
                return true;  // The device is off
            }
        }
        return false;  // The device should remain off outside of the tL to tD window
    } else {
        // Special case: tL is later than tD (e.g., turn on at 20:00, turn off at 02:00)
        return currentTime.hr >= tL.hr || (currentTime.hr == tL.hr and currentTime.min >= tL.min);
    }
}

