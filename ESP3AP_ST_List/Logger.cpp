/*
 * LOG.cpp
 *
 *  Created on: 07.02.2022
 *      Author: vikto
 */

#include "Logger.h"

Logger::Logger() {
}

void Logger::print(String str){
	if (LOG_LEVEL != 0) {
		Serial.print(str);
	}
}

void Logger::print(int prm){
	if (LOG_LEVEL != 0) {
		Serial.print(prm);
	}
}

void Logger::println(){
	if (LOG_LEVEL != 0) {
		Serial.println();
	}
}

void Logger::println(String str){
	if (LOG_LEVEL != 0) {
		Serial.println(str);
	}
}

void Logger::println(IPAddress prm){
	if (LOG_LEVEL != 0) {
		Serial.println(prm);
	}
}
