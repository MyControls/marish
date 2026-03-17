/*
 * Parameter.cpp
 *
 *  Created on: 26.01.2022
 *      Author: vikto
 */

#include "Parameter.h"

Parameter::Parameter() {
}

Parameter::Parameter(tinyxml2::XMLElement* parameterElement) {
	setAttributes(parameterElement);
}

String Parameter::getName(){
	return fName;
}

/*
 *             <parameter name="status" description="status of the valve" type="enum">
 *                 <values>
 *                     <value name="open" default="true" />
 *                     <value name="closed" />
 *                 </values>
 *             </parameter>
 *
 *             <parameter name="time" description="sleep time in milliseconds" type="int" >
 *					<range min="100" max="100000" default="1000" />
 *	  		   </parameter>
 */
void Parameter::setAttributes(tinyxml2::XMLElement* parameterElement){
	String name = parameterElement->FindAttribute("name")->Value();
	fName = name;
	String description = parameterElement->FindAttribute("description")->Value();
	fDescription = description;
	String type = parameterElement->FindAttribute("type")->Value();
	fType = type;
	if (type.equals("enum")) {
		tinyxml2::XMLElement* itemsElement = parameterElement->FirstChildElement("values");
		parseItems(itemsElement);
	}
	else {
		tinyxml2::XMLElement* rangeElement = parameterElement->FirstChildElement("range");
		fRange = new Range(rangeElement);
	}
}

/**
 *                 <values>
 *                     <value name="open" default="true" />
 *                     <value name="closed" />
 *                 </values>
 */
void Parameter::parseItems(tinyxml2::XMLElement* itemsElement){
	Serial.println("Calling parseItems() method");
	Serial.println("items: ");
	Serial.println(itemsElement->Value());
	tinyxml2::XMLElement* itemElement = itemsElement->FirstChildElement("value");
	int i = 1;
	while(itemElement != nullptr) {
		String title = "value_element_"	+ (String)i;
		Serial.println(title);
		String name = itemElement->FindAttribute("name")->Value();
		Serial.println(name);
		Item* item = new Item(itemElement);
		itemList.push_back(item);
		itemElement = itemElement->NextSiblingElement("value");
		i++;
	}
}

String Parameter::getDescription(){
	return fDescription;
}

String Parameter::getType(){
	return fType;
}

Range* Parameter::getRange(){
	return fRange;
}

std::vector<Item*> Parameter::getItemList(){
	return itemList;
}

int Parameter::getItemNum() {
	return itemList.size();
}

String Parameter::toString() {
	String str;
	str = "Parameter[" + getName() + " " + getDescription() + " " + getType() + "]";
	return str;
}

