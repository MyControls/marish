/*
 * DeviceValue.h
 *
 *  Created on: 14 Jan 2022
 *      Author: vikto
 */

#include "WString.h"
#include <tinyxml2.h>
#include <WiFi.h>

#ifndef DEVICEVALUE_H_
#define DEVICEVALUE_H_

class Property {
public:
	Property();
	Property(tinyxml2::XMLElement* paramElement);
	String toString();
	bool equals(String value);
	void setAttributes(tinyxml2::XMLElement* paramElement);
	String getName();
	String getType();
	String getValue();
	String getUnit();
	void setName(String name);
	void setType(String type);
	void setValue(String value);
private:
	String fName;
	String fType;
	String fValue;
	String fUnit;
};

#endif /* DEVICEVALUE_H_ */
