/*
 * Range.h
 *
 *  Created on: 28.01.2022
 *      Author: vikto
 */

#ifndef RANGE_H_
#define RANGE_H_

#include "tinyxml2.h"
#include "WString.h"


class Range {
public:
	Range();
	Range(tinyxml2::XMLElement* parameterElement);
	void setAttributes(tinyxml2::XMLElement*parameterElement);
	String getMin();
	String getMax();
	String getDefault();
	String toString();
private:
	String fMin;
	String fMax;
	String fDefault;
};

#endif /* RANGE_H_ */
