#ifndef ESP_BASICS_H
#define ESP_BASICS_H

#include "ESPBasicsPlatform.h"
#include "ESPBasicsLog.h"
#include "ESPBasicsSystem.h"
#include "ESPBasicsStorage.h"
#include "ESPBasicsTimer.h"
#include "ESPBasicsGPIO.h"

#if ESP_BASICS_HAS_WIFI
  #include "ESPBasicsWeb.h"
  #include "ESPBasicsOTA.h"
  #include "ESPBasicsWiFi.h"
  #include "ESPBasicsNTP.h"
  #include "ESPBasicsMDNS.h"
  #include "ESPBasicsHTTP.h"
#endif

#endif
