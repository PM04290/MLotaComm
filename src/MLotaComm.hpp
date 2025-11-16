/* Replace MLiotComm
 *  
 *  Version 1.0
 *  
 *  Tested on ESP32 (many types), ATtiny new series, ATtiny84, AVR Nano
 * 
 */
#pragma once

#if defined(__AVR_ATtiny24__) || defined(__AVR_ATtiny44__) || defined(__AVR_ATtiny84__)
#include <tinySPI.h>
#define SPIClass tinySPI
#define digitalPinToInterrupt(p)  ((p) == 8 ? 0 : NOT_AN_INTERRUPT)
#else
#include <SPI.h>
#endif

#if (ESP32)
#define ISR_PREFIX ARDUINO_ISR_ATTR
#else
#define ISR_PREFIX
#endif

#include "MLotaPacket.h"

#if defined(ML_SX1278)
#include "MLotaSX1278.hpp"
#define LoRaRadio LoRaSX1278 
#endif

class RadioLink {
  public:
    using UserCallback = void (*)(uint8_t, rl_packet_t*);

    RadioLink()
      : radio() {
      _waitOnTx = true;
      userCb = nullptr;
    }

    RadioLink(uint8_t nss, uint8_t rst, uint8_t dio0)
      : radio(nss, rst, dio0) {
      _waitOnTx = true;
      userCb = nullptr;
    }

    bool begin(long frequency, UserCallback cb, uint8_t power, uint8_t radioDistance)
    {
      userCb = cb;
      if (radio.begin(frequency, power))
      {
        radio.setRxCallback(_rxStatic, this);
        radio.setTxCallback(_txStatic, this);
        delay(5);
        setRadioDistance(radioDistance);
        radio.receiveMode();
        return true;
      }
      return false;
    }

    void setRadioDistance(uint8_t n) // 0 .. 3
    {
      if (n == 3) {
        radio.setSpreadingFactor(11);   // 7 .. 12
        radio.setSignalBandwidth(6);    // 0 .. 9
        radio.setCodingRate4(4);        // 1 .. 4
        return;
      }
      if (n == 2) {
        radio.setSpreadingFactor(10);   // 7 .. 12
        radio.setSignalBandwidth(6);    // 0 .. 9
        radio.setCodingRate4(3);        // 1 .. 4
        return;
      }
      if (n == 1) {
        radio.setSpreadingFactor(9);   // 7 .. 12
        radio.setSignalBandwidth(7);   // 0 .. 9
        radio.setCodingRate4(2);       // 1 .. 4
        return;
      }
      // Default : SF=7, BW = 7, CR=1
      radio.setSpreadingFactor(7);   // 7 .. 12
      radio.setSignalBandwidth(8);   // 0 .. 9
      radio.setCodingRate4(1);       // 1 .. 4
    }

    void publishPaquet(rl_packets* packet, byte version = 0)
    {
      if (version == 0 || version == RL_CURRENT_VERSION)
      {
        packet->current.crc = CRC_PRELOAD;
        for (uint8_t i = 0; i < sizeof(rl_packets) - 1; i++)
        {
          packet->current.crc += ((uint8_t *)&packet->current)[i];
        }
        _TXdone = false;
        radio.write((uint8_t *)packet, sizeof(packet->current));
        while (_waitOnTx && !_TXdone) {
          yield(); delay(2);
        }
        return;
      }
    }

    bool isSending()
    {
        return !_TXdone;
    }

    int lqi()
    {
      return radio.lqi();
    }

    void publishBool(byte destinationid, byte senderid, byte childid, const uint8_t value, byte version = 0)
    {
      rl_packets packet;
      switch (version) {
        case 1:
        default:
          packet.current.destinationID = destinationid;
          packet.current.senderID = senderid;
          packet.current.childID = childid;
          packet.current.sensordataType = (E_BINARYSENSOR << 3) + D_BOOL;
          packet.current.data.num.value = value;
          break;
      }
      publishPaquet(&packet, version);
    }

    void publishNum(byte destinationid, byte senderid, byte childid, const long value, byte version = 0)
    {
      rl_packets packet;
      switch (version) {
        case 1:
        default:
          packet.current.destinationID = destinationid;
          packet.current.senderID = senderid;
          packet.current.childID = childid;
          packet.current.sensordataType = (E_NUMERICSENSOR << 3) + D_NUM;
          packet.current.data.num.value = value;
          packet.current.data.num.divider = 1;
          break;
      }
      publishPaquet(&packet, version);
    }

    void publishFloat(byte destinationid, byte senderid, byte childid, const long value, const int divider, byte version = 0)
    {
      rl_packets packet;
      switch (version) {
        case 1:
        default:
          packet.current.destinationID = destinationid;
          packet.current.senderID = senderid;
          packet.current.childID = childid;
          packet.current.sensordataType =  (E_NUMERICSENSOR << 3) + D_FLOAT;
          packet.current.data.num.value = value;
          packet.current.data.num.divider = divider;
          break;
      }
      publishPaquet(&packet, version);
    }

    void publishSwitch(byte destinationid, byte senderid, byte childid, const uint8_t value, byte version = 0)
    {
      rl_packets packet;
      switch (version) {
        case 1:
        default:
          packet.current.destinationID = destinationid;
          packet.current.senderID = senderid;
          packet.current.childID = childid;
          packet.current.sensordataType = (E_SWITCH << 3) + D_NUM;
          packet.current.data.num.value = value;
          packet.current.data.num.divider = 1;
          break;
      }
      publishPaquet(&packet, version);
    }

    void publishText(byte destinationid, byte senderid, byte childid, const char* text, byte version = 0)
    {
      rl_packets packet;
      byte l = strlen(text);
      if (l > MAX_PACKET_DATA_LEN) {
        l = MAX_PACKET_DATA_LEN;
      }
      switch (version) {
        case 1:
        default:
          packet.current.destinationID = destinationid;
          packet.current.senderID = senderid;
          packet.current.childID = childid;
          packet.current.sensordataType =  (E_TEXTSENSOR << 3) + D_TEXT;
          strncpy(packet.current.data.text, text, l);
          if (l < MAX_PACKET_DATA_LEN) {
            packet.current.data.text[l] = 0;
          }
          break;
      }
      publishPaquet(&packet, version);
    }

    void publishTag(byte destinationid, byte senderid, byte childid, const uint32_t tagH, const uint32_t tagL, const byte readerID, const byte readerType, byte version = 0)
    {
      rl_packets packet;
      switch (version) {
        case 1:
        default:
          packet.current.destinationID = destinationid;
          packet.current.senderID = senderid;
          packet.current.childID = childid;
          packet.current.sensordataType =  (E_TAG << 3) + D_TAG;
          packet.current.data.tag.tagH = tagH;
          packet.current.data.tag.tagL = tagL;
          packet.current.data.tag.readerID = readerID;
          packet.current.data.tag.readerType = readerType;
          break;
      }
      publishPaquet(&packet, version);
    }

    void publishRaw(byte destinationid, byte senderid, byte childid, const uint8_t* data, const byte len, byte version = 0)
    {
      rl_packets packet;
      switch (version) {
        case 1:
        default:
          packet.current.destinationID = destinationid;
          packet.current.senderID = senderid;
          packet.current.childID = childid;
          packet.current.sensordataType =  (E_CUSTOM << 3) + D_RAW;
          for (byte b = 0; b < len && b < MAX_PACKET_DATA_LEN; b++) {
            packet.current.data.rawByte[b] = data[b];
          }
          break;
      }
      publishPaquet(&packet, version);
    }

    void publishLight(byte destinationid, byte senderid, byte childid, uint8_t state, uint8_t brightness, uint16_t temperature, uint8_t red, uint8_t green, uint8_t blue, byte version = 0)
    {
      rl_packets packet;
      switch (version) {
        case 1:
        default:
          packet.current.destinationID = destinationid;
          packet.current.senderID = senderid;
          packet.current.childID = childid;
          packet.current.sensordataType =  (E_LIGHT << 3) + D_RAW;
          packet.current.data.light.state = state;
          packet.current.data.light.brightness = brightness;
          packet.current.data.light.temperature = temperature;
          packet.current.data.light.red = red;
          packet.current.data.light.green = green;
          packet.current.data.light.blue = blue;
          break;
      }
      publishPaquet(&packet, version);
    }

    void publishCover(byte destinationid, byte senderid, byte childid, uint8_t command, uint8_t position, byte version = 0)
    {
      rl_packets packet;
      switch (version) {
        case 1:
        default:
          packet.current.destinationID = destinationid;
          packet.current.senderID = senderid;
          packet.current.childID = childid;
          packet.current.sensordataType =  (E_COVER << 3) + D_RAW;
          packet.current.data.cover.state = 0;
          packet.current.data.cover.command = command;
          packet.current.data.cover.position = position;
          break;
      }
      publishPaquet(&packet, version);
    }

    void publishConfig(byte destinationid, byte senderid, rl_configs_t* cnf, rl_conf_t cnfIdx, byte version = 0)
    {
      rl_packets packet;
      switch (version) {
        case 1:
        default:
          packet.current.destinationID = destinationid;
          packet.current.senderID = senderid;
          packet.current.childID = RL_ID_CONFIG;
          packet.current.sensordataType =  (E_CONFIG << 3) + (cnfIdx & 0x7);
          memcpy(&packet.current.data.configs, cnf, sizeof(rl_configs_t));
          break;
      }
      publishPaquet(&packet, version);
    }

  private:
    LoRaRadio radio;
    UserCallback userCb;
    bool _TXdone;
    bool _waitOnTx;
    rl_packet_t currentPacket;

    static void _rxStatic(void* selfPtr, int len) {
      reinterpret_cast<RadioLink*>(selfPtr)->_handleRx(len);
    }
    static void _txStatic(void* selfPtr) {
      reinterpret_cast<RadioLink*>(selfPtr)->_handleTx();
    }

    void _handleRx(int packetSize) {
      if (packetSize == 0) return;
      if ((size_t)packetSize > sizeof(currentPacket)) packetSize = sizeof(currentPacket);
      byte* raw = (byte*)&currentPacket;
      radio.read(raw, packetSize);
      uint8_t crc = CRC_PRELOAD;
      for (uint8_t i = 0; i < packetSize - 1; i++)
      {
        crc += raw[i];
      }
      if (crc != currentPacket.crc)
      {
        return;
      }
      if (userCb)
      {
        userCb(packetSize, &currentPacket);
      }
    }

    void _handleTx() {
      _TXdone = true;
      radio.receiveMode();
    }

};
