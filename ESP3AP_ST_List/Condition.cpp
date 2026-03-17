/*
 * Condition.cpp
 *
 *  Created on: 24.01.2022
 *      Author: vikto
 */

#include "Condition.h"

Condition::Condition() {
}

Condition::Condition(tinyxml2::XMLElement* conditionElement){
	setAttributes(conditionElement);
}

/**
 * Checks condition.
 * Compares value of defined property with the target value of the condition over the chosen operator.
 *
 *
 *
 */
bool Condition::checkCondition(Property* property){
	Serial.println("Calling method checkCondition() of  " + toString());
	boolean result = false;
	String type = property->getType();
	String currentValue = property->getValue();
	if (OP_LOWER.equals(getOperator())) {
		if (TYPE_INT.equals(type)) {
			int currentValueInt = currentValue.toInt();
			int targetValueInt = getTargetValue().toInt();
			result = currentValueInt < targetValueInt;
		}
		else if (TYPE_FLOAT.equals(type)) {
			float currentValueFloat = currentValue.toFloat();
			float targetValueFloat = getTargetValue().toFloat();
			result = currentValueFloat < targetValueFloat;
		}
	}
	else if (OP_LOWER_EQUALS.equals(getOperator())) {
		if (TYPE_INT.equals(type)) {
			int currentValueInt = currentValue.toInt();
			int targetValueInt = getTargetValue().toInt();
			result = currentValueInt <= targetValueInt;
		}
		else if (TYPE_FLOAT.equals(type)) {
			float currentValueFloat = currentValue.toFloat();
			float targetValueFloat = getTargetValue().toFloat();
			result = currentValueFloat <= targetValueFloat;
		}
	}
	else if (
			OP_EQUALS.equals(getOperator())) {
		if (TYPE_INT.equals(type)) {
			int currentValueInt = currentValue.toInt();
			int targetValueInt = getTargetValue().toInt();
			result = currentValueInt == targetValueInt;
		}
		else if (TYPE_FLOAT.equals(type)) {
			float currentValueFloat = currentValue.toFloat();
			float targetValueFloat = getTargetValue().toFloat();
			result = currentValueFloat == targetValueFloat;
		}
		else if (TYPE_ENUM.equals(type)) {
			result = currentValue.equals(getTargetValue());
		}
	}
	else if (OP_GREATER_EQUALS.equals(getOperator())) {
		if (TYPE_INT.equals(type)) {
			int currentValueInt = currentValue.toInt();
			int targetValueInt = getTargetValue().toInt();
			result = currentValueInt >= targetValueInt;
		}
		else if (TYPE_FLOAT.equals(type)) {
			float currentValueFloat = currentValue.toFloat();
			float targetValueFloat = getTargetValue().toFloat();
			result = currentValueFloat >= targetValueFloat;
		}
	}
	else if (OP_GREATER.equals(getOperator())) {
		if (TYPE_INT.equals(type)) {
			int currentValueInt = currentValue.toInt();
			int targetValueInt = getTargetValue().toInt();
			result = currentValueInt > targetValueInt;
		}
		else if (TYPE_FLOAT.equals(type)) {
			float currentValueFloat = currentValue.toFloat();
			float targetValueFloat = getTargetValue().toFloat();
			result = currentValueFloat > targetValueFloat;
		}
	}
	if (result) {
		Serial.println (toString() + "fulfilled");
	}
	else{
		Serial.println (toString() + "not fulfilled");
	}
	return result;
}
/**
 *	<condition devicemac="CC:50:E3:56:9D:E0" property="temperature" operator="LOWER_EQUALS" targetvalue="20.00" />
 *
 */
void Condition::setAttributes(tinyxml2::XMLElement* conditionElement) {
	String devicemac = conditionElement->FindAttribute("devicemac")->Value();
	fDeviceMac = devicemac;
	String property = conditionElement->FindAttribute("property")->Value();
	fProperty = property;
	String op = conditionElement->FindAttribute("operator")->Value();
	fOperator = op;
	String targetValue = conditionElement->FindAttribute("targetvalue")->Value();
	fTargetValue = targetValue;
}

String Condition::getDeviceMac(){
	return fDeviceMac;
}

String Condition::getProperty(){
	return fProperty;
}

String Condition::getOperator(){
	return fOperator;
}

String Condition::getTargetValue(){
	return fTargetValue;
}

String Condition::toString(){
	String str;
	str = "Condition[" + getDeviceMac() + " " + getProperty() + " " + getOperator() + " " + getTargetValue() + "]";
	return str;
}
