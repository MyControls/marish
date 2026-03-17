/*
 * Device.h
 *
 *  Created on: 11 Jan 2022
 *      Author: vikto
 */

#include "WString.h"
#include <WiFi.h>
#include <tinyxml2.h>
#include "Function.h"
#include "Property.h"

#ifndef DEVICE_H_
#define DEVICE_H_

class Device {
public:
	Device();
	Device(String ipAddress, String macAddress);
	String getIpAddress();
	String getMacAddress();
	String getDescription();
	String getDeviceName();
	String getLastUpdated();
	String toString();
	void setIpAddress(String ipAddress);
	void setMacAddress(String macAddress);
	void setDeviceType(int deviceType);
	void setDescription(String description);
	void setProperty(Property* value);
	void setDeviceName(String name);
	void setLastupdated(String lastUpdated);
	std::vector<Property*> getPropertyList();
	std::vector<Function*> getFunctionList();
	Property* getProperty(String name);
	int getDeviceType();
	int updateFromResponse(String response);
	Property* findPropertyByName(String name);
	Function* getFunctionForName(String functionName);
	int getPropertyNum();
	int getFunctionNum();

private:
	int fDeviceType;
	String fIpAddress;
	String fMacAddress;
	String fDescription;
	String fDeviceName;
	String fLastUpdated;
	std::vector<Property*> propertyList;
	std::vector<Function*> functionList;
	void removePropertyByName(String name);
	int findPropertyPosByName(String name);
	int findFunctionPosByName(String name);
	int parseResponse(String response, tinyxml2::XMLDocument *xmlDocument);
	void parseProperties(tinyxml2::XMLElement *propertiesElement);
	void parseFunctions(tinyxml2::XMLElement *actionlistElement);
	tinyxml2::XMLDocument xmlDocument;

};

#endif /* DEVICE_H_ */
