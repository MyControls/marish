/*
 * Action.cpp
 *
 *  Created on: 28.01.2022
 *      Author: vikto
 */

#include "Action.h"

Action::Action() {
}
Action::Action(tinyxml2::XMLElement *actionElement) {
	setAttributes(actionElement);
}
/**
 *		<action devicemac="CC:50:E3:56:9D:E0" deviceactionname="setSleepTime" targetvalue="2000" />
 */
void Action::setAttributes(tinyxml2::XMLElement *actionElement) {
	String devicemac = actionElement->FindAttribute("devicemac")->Value();
	fDeviceMac = devicemac;
	String deviceactionname = actionElement->FindAttribute("deviceactionname")->Value();
	fFunction = deviceactionname;
	String targetvalue = actionElement->FindAttribute("targetvalue")->Value();
	fTargetValue = targetvalue;
}

void Action::execute() {

	Serial.println("!!! " + toString() + " executed !!!");
}

String Action::toString() {
	String str;
	str = "Action[" + getDeviceMac() + " " + getFunction() + " " + getTargetValue() + "]";
	return str;
}

String Action::getDeviceMac() {
	return fDeviceMac;
}

String Action::getFunction() {
	return fFunction;
}

String Action::getTargetValue() {
	return fTargetValue;
}

String Action::getLastExectuteTime() {
	return fLastExecutionTime;
}

void Action::setLastExectuteTime(String lastExecutionTime) {
	fLastExecutionTime = lastExecutionTime;
}
