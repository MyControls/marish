/*
 * Action.h
 *
 *  Created on: 24.01.2022
 *      Author: vikto
 */

#ifndef FUNCTION_H_
#define FUNCTION_H_

#include "WString.h"
#include "Parameter.h"
#include <tinyxml2.h>
#include <WiFi.h>

class Function {
public:
	Function();
	Function(tinyxml2::XMLElement* paramElement);
	void execute();
	void setAttributes(tinyxml2::XMLElement* actionElement);
	String getName();
	String getDescription();
	Parameter* getParameter();
	String getVerifyProperty();
	String getCommand();
	String toString();
private:
	String fName;
	String fDescription;
	String fCommand;
	String fVerificationProperty;
	Parameter* fParameter;
};

#endif /* FUNCTION_H_ */
