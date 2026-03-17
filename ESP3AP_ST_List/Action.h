/*
 * Action.h
 *
 *  Created on: 28.01.2022
 *      Author: vikto
 */

#ifndef ACTION_H_
#define ACTION_H_

#include <WiFi.h>
#include "tinyxml2.h"
#include "WString.h"

class Action {
public:
	Action();
	Action(tinyxml2::XMLElement* actionElement);
	void setAttributes(tinyxml2::XMLElement* actionElement);
	void execute();
	void setLastExectuteTime(String lastEcexutionTime);
	String toString();
	String getDeviceMac();
	String getFunction();
	String getTargetValue();
	String getLastExectuteTime();
private:
	String fDeviceMac;
	String fFunction;
	String fTargetValue;
	String fLastExecutionTime;
};

#endif /* ACTION_H_ */
