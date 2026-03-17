/*
 * Item.h
 *
 *  Created on: 28.01.2022
 *      Author: vikto
 */

#ifndef ITEM_H_
#define ITEM_H_

#include "tinyxml2.h"
#include "WString.h"
#include <WiFi.h>

class Item {
public:
	Item();
	Item(tinyxml2::XMLElement* ItemElement);
	void setAttributes(tinyxml2::XMLElement* ItemElement);
	String getValue();
	bool isDefault();
	String toString();
private:
	String fValue;
	bool fDefault = false;
};

#endif /* ITEM_H_ */
