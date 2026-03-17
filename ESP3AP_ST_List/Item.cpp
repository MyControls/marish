/*
 * Item.cpp
 *
 *  Created on: 28.01.2022
 *      Author: vikto
 */

#include "Item.h"

Item::Item() {
}

Item::Item(tinyxml2::XMLElement* itemElement) {
	setAttributes(itemElement);
}

/**
 *  <value name="open" default="true" />
 */
void Item::setAttributes(tinyxml2::XMLElement* itemElement) {
	String value = itemElement->FindAttribute("name")->Value();
	fValue = value;
	const tinyxml2::XMLAttribute *attr = itemElement->FindAttribute("default");
	if (attr != nullptr) {
		fDefault = true;
	}

}

String Item::getValue(){
	return fValue;
}

bool Item::isDefault() {
	return fDefault;
}

String Item::toString() {
	String str;
	str = "Item[" + getValue() + "]";
	return str;
}


