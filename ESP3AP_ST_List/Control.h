/*
 * Control.h
 *
 *  Created on: 24.01.2022
 *      Author: vikto
 */

#ifndef CONTROL_H_
#define CONTROL_H_

#include <sstream>
#include "Condition.h"
#include "Action.h"

class Control {
public:
	Control();
	Control(tinyxml2::XMLElement* controlElement);
	bool isActive();
	void execute();
	void setAttributes(tinyxml2::XMLElement* controlElement);
	String toString();
	std::vector<Condition*> getConditionList();
	std::vector<Action*> getActionList();
	String getName();
	String getDescription();

private:
	bool fActive;
	String fName;
	String fDescription;
	std::vector<Condition*> conditionList;
	std::vector<Action*> actionList;
	void parseConditions(tinyxml2::XMLElement *conditionsElement);
	void parseActions(tinyxml2::XMLElement *actionsElement);
};

#endif /* CONTROL_H_ */
