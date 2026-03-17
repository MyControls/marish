/*
 * DeviceValue.cpp
 *
 *  Created on: 14 Jan 2022
 *      Author: vikto
 */

#include "Property.h"

Property::Property() {
	fName = "";
	fType = "";
	fValue = "";
	fUnit = "";
	Serial.println(toString() + "created");
}

Property::Property(tinyxml2::XMLElement* paramElement) {
	setAttributes(paramElement);
	Serial.println(toString() + "created");
}

String Property::toString() {
	String str;
	str = "Property[" + getName() + " " + getType() + " " + getValue() + " " + getUnit() + "]";
	return str;
}

bool Property::equals(String aValue){
	return 0 == fValue.equals(aValue);
}

/**
 * Setting attributes
 * - name
 * - type
 * - value
 * - unit
 *  from XMLElement.
 */
void Property::setAttributes(tinyxml2::XMLElement* paramElement) {
	String name = paramElement->FindAttribute("name")->Value();
	fName = name;
	String type = paramElement->FindAttribute("type")->Value();
	fType = type;
	String value = paramElement->FindAttribute("value")->Value();
	fValue = value;
	const tinyxml2::XMLAttribute *attr = paramElement->FindAttribute("unit");
	if (attr != nullptr) {
		fUnit = attr->Value();
	}
}
String Property::getName(){
	return fName;
}
String Property::getType(){
	return fType;
}
String Property::getValue(){
	return fValue;
}
String Property::getUnit(){
	return fUnit;
}
void Property::setName(String name) {
	fName = name;
}
void Property::setType(String type) {
	fType = type;
}
void Property::setValue(String value) {
	fValue = value;
}
