/*
 * MyApplication.h
 *
 *  Created on: 11 Jan 2022
 *      Author: vikto
 */
#include <HttpClient.h>
#include <WiFi.h>
#include "esp_wifi.h"
#include "Device.h"
#include <tinyxml2.h>
#include <sstream>
#include "Control.h"
#include "Property.h"
#include "Logger.h"
#include "time.h"
#include <EEPROM.h>
#include "SPIFFS.h"


#ifndef MYAPPLICATION_H_
#define MYAPPLICATION_H_

class MyApplication {
public:
	String DEFAULT_CONTROL_LIST_XML;
	MyApplication();
	void setup();
	void doIteration();
	void findDeviceByMac(String mac);
	void createStatusHtml();
	void setControlList(String controlsInput);
	String createStatusXml();
	String getHtmlText();
	void saveDataToEeprom();

private:
	std::vector<Device*> deviceList;
	std::vector<Control*> controlList;
	Device* fTimer;
	const char* ntpServer = "pool.ntp.org";
	const long  gmtOffset_sec = 3600;
	const int   daylightOffset_sec = 3600;
	const char* updateDnsUrl = "https://ipv4.cloudns.net/api/dynamicURL/?q=NTk4OTIyNTozODAwNDI2MzU6MmJiMjJkMzAwMTE4MGEwZDA4MWM0YWRhOWZmZjcyMzBmY2FmZGM4YzhlNWUxNWJmNWMyMjU3NmJjMjNhZjI3ZA";
							  //"https://ipv4.cloudns.net/api/dynamicURL/?q=NDg5MDMwOToyOTA1NDg0Njc6NDc5MjIyNTAwOTZhNTE0OGE4NDNlNmNhMTZlOTA1NjE1NGMxY2YxYTQ3NjJmOTNkZmFkOTEyNmU4NzI3NmE4NQ";
							  //"https://ipv4.cloudns.net/api/dynamicURL/?q=NDY0OTYzMzoyNzQ2NDkyMTQ6OWVmMzUwODk1YmZlYTQwNTNlYjI0OTFlMDliODlhNGFlZDJkNTk5YjY2MGVmMzYxZWViMDI1YThkNWNmMjU1NQ";
	void updateDeviceList();
	int updateDeviceState(Device *device);
	void executeControls();
	int parseControls(tinyxml2::XMLDocument *xmlDocument);
	bool checkConditions(Control *control);
	void executeActions(Control *control);
	int findDevicePosByMac(String macAdress);
	void executeAction(Action *action, Device* device, Function *function);
	void setupTimer();
	void updateTimer();
	void readDataFromEeprom();
	void updateDns();
	void restartESP();

	String currentTimestamp;
	String startupTime = "";
	Device* resultFindDeviceByMac;
	char htmltext[10000];
	String CONST_TIMER_YEAR = "year";
	String CONST_TIMER_MONTH = "month";
	String CONST_TIMER_DAY_OF_MONTH = "day_of_month";
	String CONST_TIMER_HOUR_OF_DAY = "hour_of_day";
	String CONST_TIMER_MIN_OF_HOUR = "min_of_hour";
	String CONST_TIMER_SEC_OF_MIN = "sec_of_min";
};

#endif /* MYAPPLICATION_H_ */
