/*
 * Parameter.h
 *
 *  Created on: 26.01.2022
 *      Author: vikto
 */

#ifndef PARAMETER_H_
#define PARAMETER_H_

#include "WString.h"
#include <tinyxml2.h>
#include <WiFi.h>
#include "Item.h"
#include "Range.h"

class Parameter {
public:
	Parameter();
	Parameter(tinyxml2::XMLElement *parameterElement);
	void setAttributes(tinyxml2::XMLElement *paramElement);
	String getName();
	String getDescription();
	String getType();
	Range* getRange();
	int getItemNum();
	std::vector<Item*> getItemList();
	String toString();
private:
	String fName;
	String fDescription;
	String fType;
	Range* fRange = nullptr;
	std::vector<Item*> itemList;
	void parseItems(tinyxml2::XMLElement *valuesElement);
};

#endif /* PARAMETER_H_ */
