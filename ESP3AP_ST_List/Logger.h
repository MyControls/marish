/*
 * LOG.h
 *
 *  Created on: 07.02.2022
 *      Author: vikto
 */

#include <WiFi.h>
#include "WString.h"

#ifndef LOG_H_
#define LOG_H_

class Logger {
public:
	Logger();
	static const int LOG_LEVEL = 1;
	static void println();
	static void print(String str);
	static void print(int prm);
	static void println(String str);
	static void println(IPAddress ipa);
};
extern Logger LOG;

#endif /* LOG_H_ */
