/*
 * Control.cpp
 *
 *  Created on: 24.01.2022
 *      Author: vikto
 */

#include "Control.h"

Control::Control() {
	fActive = true;
}

Control::Control(tinyxml2::XMLElement* controlElement) {
	fActive = true;
	setAttributes(controlElement);
}


bool Control::isActive(){
	return fActive;
}

void Control::execute(){
	for (int i = 0; i < actionList.size(); ++i) {
		actionList.at(i)->execute();
	}
}
/**
 *	<control name="Szivattyu vezerles" description="Esoviz atszivattyuzasanak vezerlese" >
 *		<conditions>
 *			<condition devicemac="CC:50:E3:56:9D:E0" property="temperature" operator="LOWER_EQUALS" targetvalue="20.00" />
 *		</conditions>
 *		<actions>
 *			<action devicemac="CC:50:E3:56:9D:E0" deviceactionname="setSleepTime" targetvalue="2000" />
 *		</actions>
 *	</control>
 */
void Control::setAttributes(tinyxml2::XMLElement* controlElement){
	String name = controlElement->FindAttribute("name")->Value();
	fName = name;
	String description = controlElement->FindAttribute("description")->Value();
	fDescription = description;
	const tinyxml2::XMLAttribute * disabledAttribute = controlElement->FindAttribute("disabled");
	if (disabledAttribute != nullptr && ((String)"true").equals((String) (disabledAttribute->Value()))) {
		fActive = false;
	}
	fDescription = description;
	tinyxml2::XMLElement *conditionsElement = controlElement->FirstChildElement("conditions");
	parseConditions(conditionsElement);
	tinyxml2::XMLElement *actionsElement = controlElement->FirstChildElement("actions");
	parseActions(actionsElement);
}

/**
 *	<conditions>
 *		<condition devicemac="CC:50:E3:56:9D:E0" property="temperature" operator="LOWER_EQUALS" targetvalue="20.00" />
 *	</conditions>
 */
void Control::parseConditions(tinyxml2::XMLElement *conditionsElement) {
	Serial.println("Calling parseConditions() method");
	Serial.println("conditions: ");
	Serial.println(conditionsElement->Value());
	tinyxml2::XMLElement* conditionElement = conditionsElement->FirstChildElement("condition");
	int i = 1;
	while(conditionElement != nullptr) {
		String title = "condition_element_"	+ (String)i;
		Serial.println(title);
		String property = conditionElement->FindAttribute("property")->Value();
		String op = conditionElement->FindAttribute("operator")->Value();
		String target = conditionElement->FindAttribute("targetvalue")->Value();
		Serial.println(property + " " + op + " " + target);
		Condition* condition = new Condition(conditionElement);
		conditionList.push_back(condition);
		conditionElement = conditionElement->NextSiblingElement("condition");
		i++;
	}
}

/**
 *	<actions>
 *		<action devicemac="CC:50:E3:56:9D:E0" deviceactionname="setSleepTime" targetvalue="2000" />
 *	</actions>
 */
void Control::parseActions(tinyxml2::XMLElement *actionsElement) {
	Serial.println("Calling parseActions() method");
	Serial.println("actions: ");
	Serial.println(actionsElement->Value());
	tinyxml2::XMLElement* actionElement = actionsElement->FirstChildElement("action");
	int i = 1;
	while(actionElement != nullptr) {
		String title = "action_element_"	+ (String)i;
		Serial.println(title);
		String devicemac = actionElement->FindAttribute("devicemac")->Value();
		String deviceactionname = actionElement->FindAttribute("deviceactionname")->Value();
		String targetvalue = actionElement->FindAttribute("targetvalue")->Value();
		Serial.println(devicemac + " " + deviceactionname + " to " + targetvalue);
		Action* action = new Action(actionElement);
		actionList.push_back(action);
		actionElement = actionElement->NextSiblingElement("action");
		i++;
	}
}
std::vector<Condition*> Control::getConditionList(){
	return conditionList;
}

std::vector<Action*> Control::getActionList(){
	return actionList;
}

String Control::toString() {
	String str;
	str = "Control[" + getName() + " " + getName() + " " + getDescription() + "]";
	return str;
}

String Control::getName() {
	return fName;
}

String Control::getDescription() {
	return fDescription;
}
