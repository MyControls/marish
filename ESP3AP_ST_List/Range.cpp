/*
 * Range.cpp
 *
 *  Created on: 28.01.2022
 *      Author: vikto
 */

#include "Range.h"

Range::Range() {
}

Range::Range(tinyxml2::XMLElement* rangeElement){
	setAttributes(rangeElement);
}

String Range::getMin(){
	return fMin;
}
String Range::getMax(){
	return fMax;
}
String Range::getDefault(){
	return fDefault;
}

/**
 *  <range min="100" max="100000" default="1000" />
 *
 */
void Range::setAttributes(tinyxml2::XMLElement* rangeElement){
	String min = rangeElement->FindAttribute("min")->Value();
	fMin = min;
	String max = rangeElement->FindAttribute("max")->Value();
	fMax = max;
	const tinyxml2::XMLAttribute *attr = rangeElement->FindAttribute("default");
	if (attr != nullptr) {
		String defaultValue = attr->Value();
		fDefault = defaultValue;
	}
}


String Range::toString() {
	String str;
	str = "Range[min=" + getMin() + " max=" + getMax() + " def=" + getDefault() + "]";
	return str;
}



