/*
 * Action.cpp
 *
 *  Created on: 24.01.2022
 *      Author: vikto
 */

#include "Function.h"

#include <HttpClient.h>

Function::Function() {
}

Function::Function(tinyxml2::XMLElement* actionElement){
	setAttributes(actionElement);
}

String Function::getName(){
	return fName;
}

String Function::getDescription(){
	return fDescription;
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
void Function::setAttributes(tinyxml2::XMLElement* functionElement) {
	String name = functionElement->FindAttribute("name")->Value();
	fName = name;
	String description = functionElement->FindAttribute("description")->Value();
	fDescription = description;
	String command = functionElement->FindAttribute("command")->Value();
	fCommand = command;
	tinyxml2::XMLElement* parameterElement = functionElement->FirstChildElement("parameter");
	fParameter = new Parameter(parameterElement);
	tinyxml2::XMLElement* verificationElement = functionElement->FirstChildElement("verification");
	String verification = verificationElement->FindAttribute("name")->Value();
	fVerificationProperty = verification;
}

/**
 * Returns the parameter of the function
 */
Parameter* Function::getParameter(){
	return fParameter;
}

/**
 * Returns the verification property of the function
 */
String Function::getVerifyProperty() {
	return fVerificationProperty;
}

/**
 * Returns the command property of the function
 */
String Function::getCommand() {
	return fCommand;
}

String Function::toString() {
	String str;
	str = "Function[" + getName() + " " + getDescription() + " " + getCommand() + "]";
	return str;
}

