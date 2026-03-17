/*
 * Device.cpp
 *
 *  Created on: 11 Jan 2022
 *      Author: vikto
 */

#include "Device.h"

Device::Device() {
	fIpAddress = "";
	fMacAddress = "";
	fDeviceType = 0;
}

Device::Device(String anIpAddress, String aMacAdress) {
	fIpAddress = anIpAddress;
	fMacAddress = aMacAdress;
}

String Device::getIpAddress() {
	return fIpAddress;
}

String Device::getMacAddress() {
	return fMacAddress;
}

int Device::getDeviceType() {
	return fDeviceType;
}

String Device::getDescription() {
	return fDescription;
}

Property* Device::getProperty(String name) {
	return findPropertyByName(name);
}

String Device::getDeviceName() {
	return fDeviceName;
}

String Device::getLastUpdated() {
	return fLastUpdated;
}

void Device::setIpAddress(String anIpAddress) {
	fIpAddress = anIpAddress;
}

void Device::setMacAddress(String aMacAddress) {
	fMacAddress = aMacAddress;
}

void Device::setDeviceType(int aDeviceType) {
	fDeviceType = aDeviceType;
}

void Device::setDescription(String aDescription) {
	fDescription = aDescription;
}

void Device::setProperty(Property* aProperty) {
	removePropertyByName(aProperty->getName());
	propertyList.push_back(aProperty);
}

void Device::setDeviceName(String name) {
	fDeviceName = name;
}

void Device::setLastupdated(String aLastUpdated) {
	fLastUpdated = aLastUpdated;
}

std::vector<Property*> Device::getPropertyList() {
	return propertyList;
}

std::vector<Function*> Device::getFunctionList() {
	return functionList;
}

Property* Device::findPropertyByName(String name) {
	int pos = findPropertyPosByName(name);
	if (pos != -1) {
		return propertyList.at(pos);
	}
	return nullptr;
}

void Device::removePropertyByName(String name) {
	const int propertyPos = findPropertyPosByName(name);
	if (propertyPos != -1) {
	}

}

int Device::findPropertyPosByName(String name) {
	Serial.println("calling findPropertyPosByName for name= " + name);
	if (propertyList.size() == 0) {
		Serial.println("Property list is empty");
	}
	for (int i = 0; i < propertyList.size(); ++i) {
		if (name.equals(propertyList.at(i)->getName())) {
			Serial.println("Property found at position: " + (String)i );
			return i;
		}
	}
	Serial.println("No Property found for name = " + name);
	return -1;
}

int Device::findFunctionPosByName(String name) {
	for (int i = 0; i < functionList.size(); ++i) {
		if (name.equals(functionList.at(i)->getName())) {
			return i;
			Serial.println("Function found at position: " + (String)i );
		}
	}
	Serial.println("No Function found for name = " + name);
	return -1;
}

int Device::updateFromResponse(String response) {
//	tinyxml2::XMLDocument xmlDocument;
	if (parseResponse(response, &xmlDocument) != -1) {
		tinyxml2::XMLElement *devicestatusElement = xmlDocument.FirstChildElement("devicestatus"); // devicestatus tag
		int deviceType = devicestatusElement->IntAttribute("devicetype", 0);
		Serial.println("devicetype: ");
		Serial.println(deviceType);
		String name = devicestatusElement->FindAttribute("name")->Value();
		Serial.println("name: " + name);
		String description = devicestatusElement->FindAttribute("devicedescription")->Value();
		Serial.println("devicedescription: " + description);
		setDeviceType(deviceType);
		setDeviceName(name);
		setDescription(description);
		tinyxml2::XMLNode *valuestatusNode = devicestatusElement->FirstChild();
		tinyxml2::XMLElement *propertiesElement = valuestatusNode->FirstChildElement("properties");
		Serial.println("propertiesNode:");
		Serial.println(valuestatusNode->Value());
		Serial.println("propertiesElement:");
		Serial.println(valuestatusNode->ToElement()->Value());
		parseProperties(propertiesElement);
		tinyxml2::XMLElement *functionlistElement = devicestatusElement->FirstChildElement("functionlist");
		parseFunctions(functionlistElement);
		return 0;
	} else {
		Serial.println("Status of device " + getDeviceName() + "is not updated...");
	}
}

int Device::parseResponse(String response, tinyxml2::XMLDocument *xmlDocument) {
	int xmlDataPosBegin = response.indexOf("<devicestatus");
	String xmlString = response.substring(xmlDataPosBegin);
	xmlString.trim();
	const char *xmlData = xmlString.c_str();
	if (xmlDocument->Parse(xmlData) != tinyxml2::XML_SUCCESS) {
		Serial.println("Error parsing");
		return -1;
	}
	return 0;
}

/**
 *	 XML-Data:
 *  	<devicestatus devicetype="99" name="SHT 35" devicedescription="Jozsi a foeldnedvesseg sensor">
 *		<valuesstatus>
 *			<properties>
 *				<property name="temperature" type="float" value="nan" unit="C" />
 *				<property name="humidity" type="float" value="nan" unit="%" />
 *				<property name="moisture" type="float" value="6386.00" unit="%" />
 *				<property name="battery" type="float" value="2.91" unit="V" />
 *				<property name="sleepTime" type="int" value="1000"  />
 *			</properties>
 *		</valuesstatus>
 *		<actionlist>
 *			<action name="setSleepTime" description="Sets the sleep time in the sensor." command="/sleep/time=2000" >
 *				<parameters>
 *					<parameter name="time" description="sleep time in milliseconds" type="int" min="100" max="100000" default="1000" />
 *				</parameters>
 *				<verification name="sleepTime"  />
 *			</action>
 *		</actionlist>
 *	</devicestatus>
 **/
void Device::parseProperties(tinyxml2::XMLElement *propertiesElement) {
	Serial.println("Calling parseProperties() method");
	Serial.println("properties: ");
	Serial.println(propertiesElement->Value());
	tinyxml2::XMLElement *propertyElement = propertiesElement->FirstChildElement("property");
	int i = 1;
	while (propertyElement != nullptr) {
		String title = "property_element_" + (String) i;
		Serial.println(title);
		String name = propertyElement->FindAttribute("name")->Value();
		Serial.println("name = " + name);
		int oldPropertyPos = findPropertyPosByName(name);
		Property* property;
		if (oldPropertyPos == -1) {
			property = new Property(propertyElement);
			propertyList.push_back(property);
		} else {
			property = propertyList.at(oldPropertyPos);
			property->setAttributes(propertyElement);
		}
		propertyElement = propertyElement->NextSiblingElement("property");
		i++;
	}
}

/**
 *    <functionlist>
 *        <function name="turn" description="open or close the valve" command="/set/" >
 *            <parameter name="status" description="status of the valve" type="enum">
 *                <values>
 *                    <value name="open" default="true" />
 *                    <value name="closed" />
 *                </values>
 *            </parameter>
 *            <verification name="valvestatus"  />
 *        </function>
 *    </functionlist>
 **/
void Device::parseFunctions(tinyxml2::XMLElement *functionlistElement) {
	Serial.println("Calling parseFunctions() method");
	Serial.println("functionlist: ");
	Serial.println(functionlistElement->Value());
	tinyxml2::XMLElement *functionElement = functionlistElement->FirstChildElement("function");
	int i = 1;
	while (functionElement != nullptr) {
		String title = "function_element_" + (String) i;
		Serial.println(title);
		String name = functionElement->FindAttribute("name")->Value();
		Serial.println("name = " + name);
		int oldActionPos = findFunctionPosByName(name);
		Function* function;
		if (oldActionPos == -1) {
			function = new Function(functionElement);
			functionList.push_back(function);
		}
		else {
			function = functionList.at(oldActionPos);
			function->setAttributes(functionElement);
		}
		functionElement = functionElement->NextSiblingElement("action");
		i++;
	}
}


String Device::toString() {
	String str;
	str = "Device[" + getDeviceName() + " " + getDescription() + " " + getIpAddress() + " " + getMacAddress() + "]";
	return str;
}

Function* Device::getFunctionForName(String functionName){
	int functionPos = findFunctionPosByName(functionName);
	if (functionPos != -1) {
		return functionList.at(functionPos);
	}
}

int Device::getPropertyNum(){
	return propertyList.size();
}

int Device::getFunctionNum(){
	return functionList.size();
}
