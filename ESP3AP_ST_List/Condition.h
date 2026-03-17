/*
 * Condition.h
 *
 *  Created on: 24.01.2022
 *      Author: vikto
 */

#ifndef CONDITION_H_
#define CONDITION_H_

#include <WiFi.h>
#include "tinyxml2.h"
#include "WString.h"
#include "Property.h"

class Condition {
public:
	Condition();
	Condition(tinyxml2::XMLElement* conditionElement);
	String OP_LOWER = "LOWER";
	String OP_GREATER = "GREATER";
	String OP_EQUALS = "EQUALS";
	String OP_LOWER_EQUALS = "LOWER_EQUALS";
	String OP_GREATER_EQUALS = "GREATER_EQUALS";
	String TYPE_INT = "int";
	String TYPE_FLOAT = "float";
	String TYPE_ENUM = "enum";
	void setAttributes(tinyxml2::XMLElement* paramElement);
	String getDeviceMac();
	String getProperty();
	String getOperator();
	String getTargetValue();
	String toString();
	bool checkCondition(Property* property);

private:
	String fDeviceMac;
	String fProperty;
	String fOperator;
	String fTargetValue;
};

#endif /* CONDITION_H_ */
