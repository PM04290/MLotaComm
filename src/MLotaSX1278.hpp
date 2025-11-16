// Fork of LoRa library
// Copyright (c) Sandeep Mistry. All rights reserved.
// Licensed under the MIT license. See LICENSE file in the project root for full license information.
// Modified by M&L https://github.com/PM04290
/*
  The SX1278 has many different settings to allow the user to fully customize the range,
  data rate, and power consumption, but the most important are the following three:

    Bandwidth. The SX1278 allows to set bandwidth from 7.8 kHz to 500 kHz. The higher the
  bandwidth value, the faster the data transfer. However, this comes at a cost of lower
  total sensitivity, and therefore lower maximum range.

    Spreading Factor. In LoRa modulation, each bit of information is represented by multiple
  chirps. Spreading factor is a measure of how many chirps are there per bit of data.
  The SX1278 supports 7 different settings, the higher the spreading factor,
  the slower the data transmission and higher the range.

    Coding Rate. To improve the stability of transmission, SX1278 can perform additional
  error checking. The measure of this error checking is called coding rate and there are
  four possible values. At the lowest 4/5 coding rate, the transmission is a bit less stable,
  and a bit faster. At the highest coding rate 4/8, the link is much more reliable, but at
  the expense of slower data transmission rate.
*/
#pragma once

//
#if defined(__AVR_ATtiny84__)
const uint8_t RL_NEW_MISO           = 0;
const uint8_t RL_NEW_MOSI           = 0;
const uint8_t RL_NEW_SCLK           = 0;
const uint8_t RL_NEW_SS             = 0;
SPIClass* RL_DEFAULT_SPI            = &SPI;
const long RL_DEFAULT_SPI_FREQUENCY = 8E6; // not used
const uint8_t RL_DEFAULT_SS_PIN     = 3;
const uint8_t RL_DEFAULT_RESET_PIN  = 2;
const uint8_t RL_DEFAULT_DINT_PIN   = 8;
#elif defined(__AVR_ATtiny814__) || defined(__AVR_ATtiny1614__)
const uint8_t RL_NEW_MISO           = 0;
const uint8_t RL_NEW_MOSI           = 0;
const uint8_t RL_NEW_SCLK           = 0;
const uint8_t RL_NEW_SS             = 0;
SPIClass* RL_DEFAULT_SPI            = &SPI;
const long RL_DEFAULT_SPI_FREQUENCY = 8E6; // not used
const uint8_t RL_DEFAULT_SS_PIN     = PIN_PA4;
const uint8_t RL_DEFAULT_RESET_PIN  = PIN_PA7;
const uint8_t RL_DEFAULT_DINT_PIN   = PIN_PA6;
#elif defined(__AVR_ATtiny1616__) || defined(__AVR_ATtiny3216__) || defined(__AVR_ATtiny1617__) || defined(__AVR_ATtiny3217__)
const uint8_t RL_NEW_MISO           = 0;
const uint8_t RL_NEW_MOSI           = 0;
const uint8_t RL_NEW_SCLK           = 0;
const uint8_t RL_NEW_SS             = 0;
SPIClass* RL_DEFAULT_SPI            = &SPI;
const long RL_DEFAULT_SPI_FREQUENCY = 8E6; // not used
const uint8_t RL_DEFAULT_SS_PIN     = PIN_PA4;
const uint8_t RL_DEFAULT_RESET_PIN  = PIN_PA7;
const uint8_t RL_DEFAULT_DINT_PIN   = PIN_PA6;
#elif defined(ESP32)
#if defined(ARDUINO_LOLIN_S2_MINI)
// defining NEW spi pin
//#define RL_DEFAULT_SPI         not defined for specific SPI
const uint8_t RL_NEW_MISO           = 9;
const uint8_t RL_NEW_MOSI           = 11;
const uint8_t RL_NEW_SCLK           = 7;
const uint8_t RL_NEW_SS             = 5;
SPIClass* RL_DEFAULT_SPI            = new SPIClass(HSPI);
const long RL_DEFAULT_SPI_FREQUENCY = 8E6;
const uint8_t RL_DEFAULT_SS_PIN     =  5;
const uint8_t RL_DEFAULT_RESET_PIN  = 12;
const uint8_t RL_DEFAULT_DINT_PIN   =  3;
#elif defined(ARDUINO_LOLIN_S3_MINI)
const uint8_t RL_NEW_MISO           = 0;
const uint8_t RL_NEW_MOSI           = 0;
const uint8_t RL_NEW_SCLK           = 0;
const uint8_t RL_NEW_SS             = 0;
SPIClass* RL_DEFAULT_SPI            = &SPI;
const long RL_DEFAULT_SPI_FREQUENCY = 8E6;
const uint8_t RL_DEFAULT_SS_PIN     = 10;
const uint8_t RL_DEFAULT_RESET_PIN  =  5;
const uint8_t RL_DEFAULT_DINT_PIN   =  3;
#elif defined(ARDUINO_ESP32_POE_ISO) || defined(ARDUINO_ESP32_POE)
// defining NEW spi pin
//#define RL_DEFAULT_SPI         not defined for specific SPI
const uint8_t RL_NEW_MISO           = 15;
const uint8_t RL_NEW_MOSI           = 2;
const uint8_t RL_NEW_SCLK           = 14;
const uint8_t RL_NEW_SS             = 5;
SPIClass* RL_DEFAULT_SPI            = new SPIClass(HSPI);
const long RL_DEFAULT_SPI_FREQUENCY = 8E6;
const uint8_t RL_DEFAULT_SS_PIN     =  5;
const uint8_t RL_DEFAULT_RESET_PIN  =  4;
const uint8_t RL_DEFAULT_DINT_PIN   =  36;
#elif defined(ARDUINO_WT32_ETH01)
// defining NEW spi pin
//#define RL_DEFAULT_SPI         not defined for specific SPI
const uint8_t RL_NEW_MISO           = 15;
const uint8_t RL_NEW_MOSI           = 2;
const uint8_t RL_NEW_SCLK           = 14;
const uint8_t RL_NEW_SS             = 12;
SPIClass* RL_DEFAULT_SPI            = new SPIClass(HSPI);
const long RL_DEFAULT_SPI_FREQUENCY = 8E6;
const uint8_t RL_DEFAULT_SS_PIN     =  12;
const uint8_t RL_DEFAULT_RESET_PIN  =  4;
const uint8_t RL_DEFAULT_DINT_PIN   =  35;
#elif defined(ARDUINO_TTGO_LoRa32_v21new)
const uint8_t RL_NEW_MISO           = 0;
const uint8_t RL_NEW_MOSI           = 0;
const uint8_t RL_NEW_SCLK           = 0;
const uint8_t RL_NEW_SS             = 0;
SPIClass* RL_DEFAULT_SPI            = &SPI;
const long RL_DEFAULT_SPI_FREQUENCY = 8E6;
const uint8_t RL_DEFAULT_SS_PIN     = 18;
const uint8_t RL_DEFAULT_RESET_PIN  = 23;
const uint8_t RL_DEFAULT_DINT_PIN   = 26;
#else
const uint8_t RL_NEW_MISO           = 0;
const uint8_t RL_NEW_MOSI           = 0;
const uint8_t RL_NEW_SCLK           = 0;
const uint8_t RL_NEW_SS             = 0;
SPIClass* RL_DEFAULT_SPI            = &SPI;
const long RL_DEFAULT_SPI_FREQUENCY = 8E6;
const uint8_t RL_DEFAULT_SS_PIN     =  5;
const uint8_t RL_DEFAULT_RESET_PIN  =  4;
const uint8_t RL_DEFAULT_DINT_PIN   =  2;
#endif
#elif defined(ESP32S2)
const uint8_t RL_NEW_MISO           = 0;
const uint8_t RL_NEW_MOSI           = 0;
const uint8_t RL_NEW_SCLK           = 0;
const uint8_t RL_NEW_SS             = 0;
SPIClass* RL_DEFAULT_SPI            = &SPI;
const long RL_DEFAULT_SPI_FREQUENCY = 8E6;
const uint8_t RL_DEFAULT_SS_PIN     = 12;
const uint8_t RL_DEFAULT_RESET_PIN  =  4;
const uint8_t RL_DEFAULT_DINT_PIN   = 35;
#elif defined(__AVR_ATmega32U4__)
const uint8_t RL_NEW_MISO           = 0;
const uint8_t RL_NEW_MOSI           = 0;
const uint8_t RL_NEW_SCLK           = 0;
const uint8_t RL_NEW_SS             = 0;
SPIClass* RL_DEFAULT_SPI            = &SPI;
const long RL_DEFAULT_SPI_FREQUENCY = 8E6;
const uint8_t RL_DEFAULT_SS_PIN     = 10;
const uint8_t RL_DEFAULT_RESET_PIN  = 9;
const uint8_t RL_DEFAULT_DINT_PIN   = 7;
#else
const uint8_t RL_NEW_MISO           = 0;
const uint8_t RL_NEW_MOSI           = 0;
const uint8_t RL_NEW_SCLK           = 0;
const uint8_t RL_NEW_SS             = 0;
SPIClass* RL_DEFAULT_SPI            = &SPI;
const long RL_DEFAULT_SPI_FREQUENCY = 8E6;
const uint8_t RL_DEFAULT_SS_PIN     = 10;
const uint8_t RL_DEFAULT_RESET_PIN  = 9;
const uint8_t RL_DEFAULT_DINT_PIN   = 2;
#endif

// registers
#define REG_FIFO                 0x00
#define REG_OP_MODE              0x01
#define REG_FRF_MSB              0x06
#define REG_FRF_MID              0x07
#define REG_FRF_LSB              0x08
#define REG_PA_CONFIG            0x09
#define REG_OCP                  0x0b
#define REG_LNA                  0x0c
#define REG_FIFO_ADDR_PTR        0x0d
#define REG_FIFO_TX_BASE_ADDR    0x0e
#define REG_FIFO_RX_BASE_ADDR    0x0f
#define REG_FIFO_RX_CURRENT_ADDR 0x10
#define REG_IRQ_FLAGS            0x12
#define REG_RX_NB_BYTES          0x13
#define REG_PKT_SNR_VALUE        0x19
#define REG_PKT_RSSI_VALUE       0x1a
#define REG_RSSI_VALUE           0x1b
#define REG_MODEM_CONFIG_1       0x1d
#define REG_MODEM_CONFIG_2       0x1e
#define REG_PREAMBLE_MSB         0x20
#define REG_PREAMBLE_LSB         0x21
#define REG_PAYLOAD_LENGTH       0x22
#define REG_MODEM_CONFIG_3       0x26
#define REG_FREQ_ERROR_MSB       0x28
#define REG_FREQ_ERROR_MID       0x29
#define REG_FREQ_ERROR_LSB       0x2a
#define REG_RSSI_WIDEBAND        0x2c
#define REG_DETECTION_OPTIMIZE   0x31
#define REG_INVERTIQ             0x33
#define REG_DETECTION_THRESHOLD  0x37
#define REG_SYNC_WORD            0x39
#define REG_INVERTIQ2            0x3b
#define REG_DIO_MAPPING_1        0x40
#define REG_VERSION              0x42
#define REG_PA_DAC               0x4d

// modes
#define MODE_LONG_RANGE_MODE     0x80
#define MODE_SLEEP               0x00
#define MODE_STDBY               0x01
#define MODE_TX                  0x03
#define MODE_RX_CONTINUOUS       0x05
#define MODE_RX_SINGLE           0x06

// PA config
#define PA_BOOST                 0x80

// IRQ masks
#define IRQ_TX_DONE_MASK           0x08
#define IRQ_PAYLOAD_CRC_ERROR_MASK 0x20
#define IRQ_RX_DONE_MASK           0x40

#define RF_MID_BAND_THRESHOLD    525E6
#define RSSI_OFFSET_HF_PORT      157
#define RSSI_OFFSET_LF_PORT      164

#define MAX_PKT_LENGTH           255

// define external MAX_LORA_INSTANCES if you want more than 2
#ifndef MAX_LORA_INSTANCES
#define MAX_LORA_INSTANCES 2
#endif

class LoRaSX1278 {
  public:
    using RxCallback = void (*)(void*, int);
    using TxCallback = void (*)(void*);

    LoRaSX1278() {
      _ss = RL_DEFAULT_SS_PIN;
      _reset = RL_DEFAULT_RESET_PIN;
      _dint = RL_DEFAULT_DINT_PIN;
      _spi = RL_DEFAULT_SPI;
      rxCb = nullptr;
      rxCbArg = nullptr;
    }

    LoRaSX1278(uint8_t nss, uint8_t rst, uint8_t dio0) {
      _ss = nss;
      _reset = rst;
      _dint = dio0;
      _spi = RL_DEFAULT_SPI;
      rxCb = nullptr;
      rxCbArg = nullptr;
    }

    bool begin(long frequency, uint8_t power = 17)
    {
      registerInstance();
      //
      pinMode(_ss, OUTPUT);
      // set SS high
      digitalWrite(_ss, HIGH);
      if (_reset != 0xFF)
      {
        pinMode(_reset, OUTPUT);
        // perform reset
        digitalWrite(_reset, LOW);
        delay(10);
        digitalWrite(_reset, HIGH);
        delay(10);
      }

#if defined(__AVR_ATtiny84__)
      _spi->setDataMode(SPI_MODE0);
#endif
      // start SPI
#ifdef ESP32
      if (RL_NEW_SCLK > 0)
      {
        _spi->begin(RL_NEW_SCLK, RL_NEW_MISO, RL_NEW_MOSI, RL_NEW_SS);
      } else
      {
        _spi->begin();
      }
#else
      _spi->begin();
#endif

      // check version
      uint8_t version = readRegister(REG_VERSION);
      if (version != 0x12) {
        return 0;
      }
      // put in sleep mode
      sleep();
      // set frequency
      setFrequency(frequency);
      // set base addresses
      writeRegister(REG_FIFO_TX_BASE_ADDR, 0);
      writeRegister(REG_FIFO_RX_BASE_ADDR, 0);
      // set LNA boost
      writeRegister(REG_LNA, readRegister(REG_LNA) | 0x03);
      // set auto AGC
      writeRegister(REG_MODEM_CONFIG_3, 0x04);
      // set output power
      setTxPower(power);
      // put in standby mode
      idle();

      pinMode(_dint, INPUT);
      attachInterrupt(digitalPinToInterrupt(_dint), isrRouter, RISING);

      return 1;
    }

    void end()
    {
      _spi->end();
#if defined(__AVR_ATtiny84__)
      pinMode(4, INPUT);
      pinMode(5, INPUT);
      pinMode(6, INPUT);
#else
      if (RL_NEW_SCLK > 0)
      {
        pinMode(RL_NEW_SCLK, INPUT);
        pinMode(RL_NEW_MISO, INPUT);
        pinMode(RL_NEW_MOSI, INPUT);
      } else
      {
        pinMode(SCK, INPUT);
        pinMode(MISO, INPUT);
        pinMode(MOSI, INPUT);
      }
#endif
      // setup pins
      pinMode(_ss, INPUT);
      if (_reset != 0xFF)
      {
        pinMode(_reset, INPUT);
      }
    }

    void setRxCallback(RxCallback cb, void* arg) {
      rxCb = cb;
      rxCbArg = arg;
    }

    void setTxCallback(TxCallback cb, void* arg) {
      txCb = cb;
      txCbArg = arg;
    }

    void setTxPower(int level)
    {
      // PA BOOST
      if (level > 17)
      {
        if (level > 20)
        {
          level = 20;
        }
        // subtract 3 from level, so 18 - 20 maps to 15 - 17
        level -= 3;
        // High Power +20 dBm Operation (Semtech SX1276/77/78/79 5.4.3.)
        writeRegister(REG_PA_DAC, 0x87);
        setOCP(140);
      } else
      {
        if (level < 2)
        {
          level = 2;
        }
        //Default value PA_HF/LF or +17dBm
        writeRegister(REG_PA_DAC, 0x84);
        setOCP(100);
      }
      writeRegister(REG_PA_CONFIG, PA_BOOST | (level - 2));
    }

    int read(byte* buf, uint8_t len)
    {
      byte p = 0;
      byte available = readRegister(REG_RX_NB_BYTES);
      while (p < available && p < len)
      {
        buf[p++] = readRegister(REG_FIFO);
      }
      return p;
    }

    int write(byte* buf, uint8_t len)
    {
      beginPacket();
      // check len
      if (len > MAX_PKT_LENGTH)
      {
        len = MAX_PKT_LENGTH;
      }
      // write data
      for (size_t i = 0; i < len; i++)
      {
        writeRegister(REG_FIFO, buf[i]);
      }
      // update length
      writeRegister(REG_PAYLOAD_LENGTH, len);
      //
      endPacket();
      return len;
    }

    int receiveMode()
    {
      writeRegister(REG_DIO_MAPPING_1, 0x00); // DIO0 => RXDONE
      writeRegister(REG_OP_MODE, MODE_LONG_RANGE_MODE | MODE_RX_CONTINUOUS);
      return 1;
    }

    int transmitMode()
    {
      writeRegister(REG_OP_MODE, MODE_LONG_RANGE_MODE | MODE_TX);
      return 1;
    }

    int lqi()
    {
      int rssi = (readRegister(REG_PKT_RSSI_VALUE) - (_frequency < RF_MID_BAND_THRESHOLD ? RSSI_OFFSET_LF_PORT : RSSI_OFFSET_HF_PORT));
      float rawSNR = (int8_t)readRegister(REG_PKT_SNR_VALUE) / 4;
      if (isnan(rawSNR)) {
        return 0;
      }
      if (rawSNR < 0.0) {
        rssi += rawSNR;
      }
      return map(rssi, -128, -10, 0, 100);
    }

    uint8_t readRegister(uint8_t address)
    {
      return singleTransfer(address & 0x7f, 0x00);
    }

    void writeRegister(uint8_t address, uint8_t value)
    {
      singleTransfer(address | 0x80, value);
    }

    uint8_t singleTransfer(uint8_t address, uint8_t value)
    {
      uint8_t response;
      digitalWrite(_ss, LOW);
#if !defined(__AVR_ATtiny84__)
      _spi->beginTransaction(_spiSettings);
#endif
      _spi->transfer(address);
      response = _spi->transfer(value);
#if !defined(__AVR_ATtiny84__)
      _spi->endTransaction();
#endif
      digitalWrite(_ss, HIGH);
      return response;
    }

    void idle()
    {
      writeRegister(REG_OP_MODE, MODE_LONG_RANGE_MODE | MODE_STDBY);
    }

    void sleep()
    {
      writeRegister(REG_OP_MODE, MODE_LONG_RANGE_MODE | MODE_SLEEP);
    }

    void setFrequency(long frequency)
    {
      _frequency = frequency;
      uint64_t frf = ((uint64_t)frequency << 19) / 32000000;
      writeRegister(REG_FRF_MSB, (uint8_t)(frf >> 16));
      writeRegister(REG_FRF_MID, (uint8_t)(frf >> 8));
      writeRegister(REG_FRF_LSB, (uint8_t)(frf >> 0));
    }

    void setSpreadingFactor(int sf)
    {
      if (sf < 6) {
        sf = 6;
      } else if (sf > 12) {
        sf = 12;
      }

      if (sf == 6) {
        writeRegister(REG_DETECTION_OPTIMIZE, 0xc5);
        writeRegister(REG_DETECTION_THRESHOLD, 0x0c);
      } else {
        writeRegister(REG_DETECTION_OPTIMIZE, 0xc3);
        writeRegister(REG_DETECTION_THRESHOLD, 0x0a);
      }

      writeRegister(REG_MODEM_CONFIG_2, (readRegister(REG_MODEM_CONFIG_2) & 0x0f) | ((sf << 4) & 0xf0));
      setLdoFlag();
    }

    void setSignalBandwidth(int bw)
    {
      if (bw < 0) {
        bw = 0;
      }
      if (bw > 9) {
        bw = 9;
      }
      writeRegister(REG_MODEM_CONFIG_1, (readRegister(REG_MODEM_CONFIG_1) & 0x0f) | (bw << 4));
      setLdoFlag();
    }

    void setLdoFlag()
    {
      // Section 4.1.1.5
      long symbolDuration = 1000 / ( getSignalBandwidth() / (1L << getSpreadingFactor()) ) ;

      // Section 4.1.1.6
      bool ldoOn = symbolDuration > 16;

      uint8_t config3 = readRegister(REG_MODEM_CONFIG_3);
      bitWrite(config3, 3, ldoOn);
      writeRegister(REG_MODEM_CONFIG_3, config3);
    }

    int getSpreadingFactor()
    {
      return readRegister(REG_MODEM_CONFIG_2) >> 4;
    }

    long getSignalBandwidth()
    {
      byte bw = (readRegister(REG_MODEM_CONFIG_1) >> 4);

      switch (bw) {
        case 0: return 7.8E3;
        case 1: return 10.4E3;
        case 2: return 15.6E3;
        case 3: return 20.8E3;
        case 4: return 31.25E3;
        case 5: return 41.7E3;
        case 6: return 62.5E3;
        case 7: return 125E3;
        case 8: return 250E3;
        case 9: return 500E3;
      }

      return -1;
    }

    void setCodingRate4(int denominator)
    {
      if (denominator < 5) {
        denominator = 5;
      } else if (denominator > 8) {
        denominator = 8;
      }

      int cr = denominator - 4;

      writeRegister(REG_MODEM_CONFIG_1, (readRegister(REG_MODEM_CONFIG_1) & 0xf1) | (cr << 1));
    }

    void setOCP(uint8_t mA)
    {
      uint8_t ocpTrim = 27;
      if (mA <= 120) {
        ocpTrim = (mA - 45) / 5;
      } else if (mA <= 240) {
        ocpTrim = (mA + 30) / 10;
      }
      writeRegister(REG_OCP, 0x20 | (0x1F & ocpTrim));
    }

    bool beginPacket()
    {
      if (isTransmitting()) {
        return 0;
      }
      // put in standby mode
      idle();

      // reset FIFO address and paload length
      writeRegister(REG_FIFO_ADDR_PTR, 0);
      writeRegister(REG_PAYLOAD_LENGTH, 0);
      return 1;
    }

    bool endPacket()
    {
      writeRegister(REG_DIO_MAPPING_1, 0x40); // DIO0 => TXDONE
      // put in TX mode
      transmitMode();
      return 1;
    }

    bool isTransmitting()
    {
      uint8_t reg = readRegister(REG_OP_MODE);
      if ((reg & MODE_TX) == MODE_TX) {
        return true;
      }
      if (readRegister(REG_IRQ_FLAGS) & IRQ_TX_DONE_MASK) {
        // clear IRQ's
        writeRegister(REG_IRQ_FLAGS, IRQ_TX_DONE_MASK);
      }
      return false;
    }

  private:
    SPIClass* _spi;
#if !defined(__AVR_ATtiny84__)
    SPISettings _spiSettings;
#endif
    uint8_t _ss, _reset, _dint;
    long _frequency;

    RxCallback rxCb;
    void* rxCbArg;
    TxCallback txCb;
    void* txCbArg;

    // -------------------------------------------------------------------------
    //             TABLEAU D'INSTANCES + ROUTEUR D'INTERRUPTIONS
    // -------------------------------------------------------------------------
    static LoRaSX1278* instances[MAX_LORA_INSTANCES];

    void registerInstance()
    {
      for (uint8_t i = 0; i < MAX_LORA_INSTANCES; i++)
      {
        if (!instances[i])
        {
          instances[i] = this;
          return;
        }
      }
    }

    void handleDintRise()
    {
      int irqFlags = readRegister(REG_IRQ_FLAGS);
      if (irqFlags == 0) return;
      // clear IRQ's
      writeRegister(REG_IRQ_FLAGS, irqFlags);
      if ((irqFlags & IRQ_PAYLOAD_CRC_ERROR_MASK) == 0)
      {
        if ((irqFlags & IRQ_RX_DONE_MASK) != 0)
        {
          // received a packet
          int packetLength = readRegister(REG_RX_NB_BYTES);
          // set FIFO address to current RX address
          writeRegister(REG_FIFO_ADDR_PTR, readRegister(REG_FIFO_RX_CURRENT_ADDR));
          if (rxCb) {
            rxCb(rxCbArg, packetLength);
          }
        }
        else if ((irqFlags & IRQ_TX_DONE_MASK) != 0)
        {
          if (txCb) {
            txCb(rxCbArg);
          }
        }
      }
    }

    static void ISR_PREFIX isrRouter()
    {
      for (uint8_t i = 0; i < MAX_LORA_INSTANCES; i++)
      {
        LoRaSX1278* r = instances[i];
        if (!r) continue;
        r->handleDintRise();
      }
    }

};

LoRaSX1278* LoRaSX1278::instances[MAX_LORA_INSTANCES] = { nullptr };
