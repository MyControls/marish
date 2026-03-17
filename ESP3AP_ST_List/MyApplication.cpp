/*
 * MyApplication.cpp
 *
 *  Created on: 11 Jan 2022
 *      Author: vikto
 */
#include "MyApplication.h"

MyApplication::MyApplication() {
}

void MyApplication::setup() {
	WiFi.mode(WIFI_AP_STA);
	WiFi.softAP("MyESP32AP");
	setupTimer();
	updateDns();
	// opening valve
	DEFAULT_CONTROL_LIST_XML = "<controls>\n";
	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML
			+ " <control name=\"Csap Nyitasa\" description=\"ontozorendszer inditasa\" disabled=\"false\" >\n";
	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  <conditions>\n";
	DEFAULT_CONTROL_LIST_XML =
			DEFAULT_CONTROL_LIST_XML
					+ "   <condition devicemac=\"A8:48:FA:CD:BE:A1\" property=\"moisture\" operator=\"LOWER_EQUALS\" targetvalue=\"70.00\" />\n";
	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  </conditions>\n";
	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  <actions>\n";
	// Open valve action
	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML
			+ "   <action devicemac=\"C4:5B:BE:61:3E:58\" deviceactionname=\"turn\" targetvalue=\"open\" />\n";
	// Setting sleeptime to 2 minutes
//	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML
//			+ "   <action devicemac=\"A8:48:FA:CD:BE:A1\" deviceactionname=\"setSleepTime\" targetvalue=\"60\" />\n";
	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  </actions>\n";
	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + " </control>\n";

// closing valve
	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML
			+ " <control name=\"Csap zarasa\" description=\"ontozorendszer leallitasa\" disabled=\"false\" >\n";
	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  <conditions>\n";
	DEFAULT_CONTROL_LIST_XML =
			DEFAULT_CONTROL_LIST_XML
					+ "   <condition devicemac=\"A8:48:FA:CD:BE:A1\" property=\"moisture\" operator=\"GREATER\" targetvalue=\"80.00\" />\n";
	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  </conditions>\n";
	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  <actions>\n";
	// Closing valve action
	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML
			+ "   <action devicemac=\"C4:5B:BE:61:3E:58\" deviceactionname=\"turn\" targetvalue=\"closed\" />\n";
	// Setting sleeptime to 1 hour
//	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML
//			+ "   <action devicemac=\"A8:48:FA:CD:BE:A1\" deviceactionname=\"setSleepTime\" targetvalue=\"600\" />\n";
	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  </actions>\n";
	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + " </control>\n";

	// setting sleeptime during watering
		DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML
				+ " <control name=\"short sleeptime\" description=\"Várakozási idö lerövidítése öntözés alatt\" disabled=\"false\" >\n";
		DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  <conditions>\n";
		DEFAULT_CONTROL_LIST_XML =
				DEFAULT_CONTROL_LIST_XML
						+ "   <condition devicemac=\"C4:5B:BE:61:3E:58\" property=\"valvestatus\" operator=\"EQUALS\" targetvalue=\"open\" />\n";
		DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  </conditions>\n";
		DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  <actions>\n";
		// Setting sleeptime to 10 minutes
		DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML
				+ "   <action devicemac=\"A8:48:FA:CD:BE:A1\" deviceactionname=\"setSleepTime\" targetvalue=\"60\" />\n";
		DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  </actions>\n";
		DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + " </control>\n";
	//
		// setting sleeptime after watering
			DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML
					+ " <control name=\"short sleeptime\" description=\"Várakozási idö meghosszabbítása öntözés után\" disabled=\"false\" >\n";
			DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  <conditions>\n";
			DEFAULT_CONTROL_LIST_XML =
					DEFAULT_CONTROL_LIST_XML
							+ "   <condition devicemac=\"C4:5B:BE:61:3E:58\" property=\"valvestatus\" operator=\"EQUALS\" targetvalue=\"closed\" />\n";
			DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  </conditions>\n";
			DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  <actions>\n";
			// Setting sleeptime to 1 minute
			DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML
					+ "   <action devicemac=\"A8:48:FA:CD:BE:A1\" deviceactionname=\"setSleepTime\" targetvalue=\"600\" />\n";
			DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  </actions>\n";
			DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + " </control>\n";
		//



	// opening valve by timer
	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML
			+ " <control name=\"Csap nyitasa timerrel\" description=\"ontozorendszer inditasa timerrel\" disabled=\"true\" >\n";
	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  <conditions>\n";
	DEFAULT_CONTROL_LIST_XML =
			DEFAULT_CONTROL_LIST_XML
					+ "   <condition devicemac=\"TIMER\" property=\"hour_of_day\" operator=\"EQUALS\" targetvalue=\"20\" />\n";
	DEFAULT_CONTROL_LIST_XML =
			DEFAULT_CONTROL_LIST_XML
					+ "   <condition devicemac=\"TIMER\" property=\"min_of_hour\" operator=\"EQUALS\" targetvalue=\"15\" />\n";
	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  </conditions>\n";
	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  <actions>\n";
	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML
			+ "   <action devicemac=\"C4:5B:BE:61:3E:58\" deviceactionname=\"turn\" targetvalue=\"open\" />\n";
	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  </actions>\n";
	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + " </control>\n";

	// closing valve by timer
		DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML
				+ " <control name=\"Csap Zarasa timerrel\" description=\"ontozorendszer leallitasa timerrel\" disabled=\"true\" >\n";
		DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  <conditions>\n";
		DEFAULT_CONTROL_LIST_XML =
				DEFAULT_CONTROL_LIST_XML
						+ "   <condition devicemac=\"TIMER\" property=\"hour_of_day\" operator=\"EQUALS\" targetvalue=\"20\" />\n";
		DEFAULT_CONTROL_LIST_XML =
				DEFAULT_CONTROL_LIST_XML
						+ "   <condition devicemac=\"TIMER\" property=\"min_of_hour\" operator=\"GREATER_EQUALS\" targetvalue=\"45\" />\n";
		DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  </conditions>\n";
		DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  <actions>\n";
		DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML
				+ "   <action devicemac=\"C4:5B:BE:61:3E:58\" deviceactionname=\"turn\" targetvalue=\"closed\" />\n";
		DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  </actions>\n";
		DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + " </control>\n";

//	DEFAULT_CONTROL_LIST_XML =
//			DEFAULT_CONTROL_LIST_XML
//					+ " <control name=\"Teszt enum property\" description=\"enum tipusu property condition ban torteno felhasznalasa\" disabled=\"true\" >\n";
//	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  <conditions>\n";
//	DEFAULT_CONTROL_LIST_XML =
//			DEFAULT_CONTROL_LIST_XML
//					+ "   <condition devicemac=\"68:C6:3A:E9:3E:51\" property=\"valvestatus\" operator=\"EQUALS\" targetvalue=\"open\" />\n";
//	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  </conditions>\n";
//	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  <actions>\n";
//	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML
//			+ "   <action devicemac=\"CC:50:E3:56:9D:E0\" deviceactionname=\"setSleepTime\" targetvalue=\"2000\" />\n";
//	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "  </actions>\n";
//	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + " </control>\n";
//

	DEFAULT_CONTROL_LIST_XML = DEFAULT_CONTROL_LIST_XML + "</controls>\n";
	setControlList(DEFAULT_CONTROL_LIST_XML);
	readDataFromEeprom();
}

void MyApplication::doIteration() {
	double freeheapdbl = (double) ESP.getFreeHeap();
	double heapsizedbl = (double) ESP.getHeapSize();
	double freeheappercent = freeheapdbl / heapsizedbl * 100;
	if(freeheappercent < 40.0) {
		restartESP();
	}
	updateTimer();
	updateDeviceList();
	if (deviceList.size() != 0) {
		executeControls();
	}
}

void MyApplication::createStatusHtml() {
	double freeheapdbl = (double) ESP.getFreeHeap();
	double heapsizedbl = (double) ESP.getHeapSize();
	String freeheap = (String) (freeheapdbl / heapsizedbl * 100);
	strcpy(htmltext, "");
	strcat(htmltext, "<!DOCTYPE html><html><head><title>Example</title></head><body>");
	strcat(htmltext, "<table cellpadding=\"6\">");
	strcat(htmltext, "<tr bgcolor=\"lightgrey\">");
	strcat(htmltext, "<th colspan=\"6\"><FONT SIZE=\"6\">ESP32 Webservice</th>");
	strcat(htmltext, "</table>");
	strcat(htmltext, "<th>Started at "); strcat(htmltext, startupTime.c_str()); strcat(htmltext, " Freeheap="); strcat(htmltext, freeheap.c_str()); strcat(htmltext,"% </th>");
	strcat(htmltext, "</table>");
	strcat(htmltext, "<table rules=\"none\" cellpadding=\"6\">");
	strcat(htmltext, "</tr>");
	strcat(htmltext, "<tr bgcolor=\"lightgrey\">");

// Devices
	strcat(htmltext, "<th colspan=\"6\" align=\"left\" bgcolor=\"blue\">Devices:</th>");
	strcat(htmltext, "</tr>");
	strcat(htmltext, "<tr bgcolor=\"lightgrey\">");
	strcat(htmltext, "<th>Name</th>");
	strcat(htmltext, "<th>Description</th>");
	strcat(htmltext, "<th>MAC-Adress</th>");
	strcat(htmltext, "<th>IP-Adress</th>");
	strcat(htmltext, "<th>Type</th>");
	strcat(htmltext, "<th>Updated</th>");
	strcat(htmltext, "</tr>");
	for (int i = 0; i < deviceList.size(); ++i) {
		Device *device = deviceList.at(i);
		strcat(htmltext, "<tr frame=\"hsides\" bgcolor=\"cyan\">");
		strcat(htmltext, "<td>"); strcat(htmltext, device->getDeviceName().c_str()); strcat(htmltext, "</td>");
		strcat(htmltext, "<td align=\"left\">"); strcat(htmltext, device->getDescription().c_str()); strcat(htmltext, "</td>");
		strcat(htmltext, "<td>"); strcat(htmltext, device->getMacAddress().c_str()); strcat(htmltext, "</td>");
		strcat(htmltext, "<td>"); strcat(htmltext, device->getIpAddress().c_str()); strcat(htmltext, "</td>");
		strcat(htmltext, "<td align=\"right\">"); strcat(htmltext, ((String) device->getDeviceType()).c_str()); strcat(htmltext, "</td>");
		strcat(htmltext, "<td align=\"right\">"); strcat(htmltext, device->getLastUpdated().c_str()); strcat(htmltext, "</td>");
// Properties
		if (device->getPropertyNum() > 0) {
			strcat(htmltext, "<table rules=\"none\" cellpadding=\"6\">");
			strcat(htmltext, "</tr>");
			strcat(htmltext, "<tr bgcolor=\"lightgrey\">");
			strcat(htmltext, "<th colspan=\"6\" align=\"left\">Properties:</th>");
			strcat(htmltext, "</tr>");
			strcat(htmltext, "<tr bgcolor=\"lightgrey\">");
			strcat(htmltext, "<th>Name</th>");
			strcat(htmltext, "<th>Value</th>");
			strcat(htmltext, "<th>Unit</th>");
			strcat(htmltext, "</tr>");
			Property *property;
			for (int i = 0; i < device->getPropertyNum(); ++i) {
				property = device->getPropertyList().at(i);
				strcat(htmltext, "<tr frame=\"hsides\">");
				strcat(htmltext, "<td>"); strcat(htmltext, property->getName().c_str()); strcat(htmltext, "</td>");
				strcat(htmltext, "<td align=\"left\">"); strcat(htmltext, property->getValue().c_str()); strcat(htmltext, "</td>");
				strcat(htmltext, "<td>"); strcat(htmltext, property->getUnit().c_str()); strcat(htmltext, "</td>");
				strcat(htmltext, "</tr>");
			}
		}
		// Functions
		if (device->getFunctionNum() > 0) {
			strcat(htmltext, "<table rules=\"none\" cellpadding=\"6\">");
			strcat(htmltext, "</tr>");
			strcat(htmltext, "<tr bgcolor=\"lightgrey\">");
			strcat(htmltext, "<th colspan=\"6\" align=\"left\">Functions:</th>");
			strcat(htmltext, "</tr>");
			strcat(htmltext, "<tr bgcolor=\"lightgrey\">");
			strcat(htmltext, "<th>Name</th>");
			strcat(htmltext, "<th>Description</th>");
			strcat(htmltext, "<th>Command</th>");
			strcat(htmltext, "</tr>");
			Function *function;
			for (int i = 0; i < device->getFunctionNum(); ++i) {
				function = device->getFunctionList().at(i);
				strcat(htmltext, "<tr frame=\"hsides\">");
				strcat(htmltext, "<td>"); strcat(htmltext, function->getName().c_str()); strcat(htmltext, "</td>");
				strcat(htmltext, "<td>"); strcat(htmltext, function->getDescription().c_str()); strcat(htmltext, "</td>");
				strcat(htmltext, "<td>"); strcat(htmltext, function->getCommand().c_str()); strcat(htmltext, "</td>");
				strcat(htmltext, "</tr>");
			}
		}
		strcat(htmltext, "</tr>");
	}

// Controls
	if (controlList.size() > 0) {
		strcat(htmltext, "<table rules=\"none\" cellpadding=\"6\">");
		strcat(htmltext, "</tr>");
		strcat(htmltext, "<tr bgcolor=\"red\">");
		strcat(htmltext, "<th colspan=\"6\" align=\"left\">Controls:</th>");
		strcat(htmltext, "</tr>");
		strcat(htmltext, "<tr bgcolor=\"lightgrey\">");
		strcat(htmltext, "<th>Name</th>");
		strcat(htmltext, "<th>Description</th>");
		strcat(htmltext, "<th>Disabled</th>");
		strcat(htmltext, "</th>");
		strcat(htmltext, "</th>");
		strcat(htmltext, "</th>");
		strcat(htmltext, "</tr>");
		Control *control;
		for (int i = 0; i < controlList.size(); ++i) {
			control = controlList.at(i);
			strcat(htmltext, "<tr frame=\"hsides\" bgcolor=\"tomato\">");
			strcat(htmltext, "<td>"); strcat(htmltext, control->getName().c_str()); strcat(htmltext, "</td>");
			strcat(htmltext, "<td>"); strcat(htmltext, control->getDescription().c_str()); strcat(htmltext, "</td>");
			String disabled = control->isActive() ? "false" : "true";
			strcat(htmltext, "<td>"); strcat(htmltext, disabled.c_str()); strcat(htmltext, "</td>");
			strcat(htmltext, "</tr>");
			// Conditions
			if (control->getConditionList().size() > 0) {
				strcat(htmltext, "<table rules=\"none\" cellpadding=\"6\" >");
				strcat(htmltext, "</tr>");
				strcat(htmltext, "<tr bgcolor=\"lightgrey\">");
				strcat(htmltext, "<th colspan=\"2\" align=\"left\"> </th>");
				strcat(htmltext, "<th colspan=\"6\" align=\"left\">Conditions:</th>");
				strcat(htmltext, "</tr>");
				strcat(htmltext, "<tr bgcolor=\"lightgrey\">");
				strcat(htmltext, "<th colspan=\"2\" align=\"left\"> </th>");
				strcat(htmltext, "<th align=\"left\">DeviceMAC</th>");
				strcat(htmltext, "<th>Property</th>");
				strcat(htmltext, "<th>Operator</th>");
				strcat(htmltext, "<th>Targetvalue</th>");
				strcat(htmltext, "</tr>");
				Condition *condition;
				for (int i = 0; i < control->getConditionList().size(); ++i) {
					condition = control->getConditionList().at(i);
					strcat(htmltext, "<tr frame=\"hsides\">");
					strcat(htmltext, "<td colspan=\"2\" align=\"left\"> </td>");
					strcat(htmltext, "<td>"); strcat(htmltext, condition->getDeviceMac().c_str()); strcat(htmltext, "</td>");
					strcat(htmltext, "<td>"); strcat(htmltext, condition->getProperty().c_str()); strcat(htmltext, "</td>");
					strcat(htmltext, "<td align=\"left\">"); strcat(htmltext, condition->getOperator().c_str()); strcat(htmltext, "</td>");
					strcat(htmltext, "<td>"); strcat(htmltext, condition->getTargetValue().c_str()); strcat(htmltext, "</td>");
					strcat(htmltext, "</tr>");
				}
			}
			// Actions
			if (control->getActionList().size() > 0) {
				strcat(htmltext, "<table rules=\"none\" cellpadding=\"6\">");
				strcat(htmltext, "</tr>");
				strcat(htmltext, "<tr bgcolor=\"lightgrey\">");
				strcat(htmltext, "<th colspan=\"2\" align=\"left\"> </th>");
				strcat(htmltext, "<th colspan=\"6\" align=\"left\">Actions:</th>");
				strcat(htmltext, "</tr>");
				strcat(htmltext, "<tr bgcolor=\"lightgrey\">");
				strcat(htmltext, "<th colspan=\"2\" align=\"left\"> </th>");
				strcat(htmltext, "<th>DeviceMAC</th>");
				strcat(htmltext, "<th>Function</th>");
				strcat(htmltext, "<th>Targetvalue</th>");
				strcat(htmltext, "<th>Timestamp last executed</th>");
				strcat(htmltext, "</tr>");
				Action *action;
				for (int i = 0; i < control->getActionList().size(); ++i) {
					action = control->getActionList().at(i);
					strcat(htmltext, "<tr frame=\"hsides\">");
					strcat(htmltext, "<td colspan=\"2\" align=\"left\"> </td>");
					strcat(htmltext, "<td>"); strcat(htmltext, action->getDeviceMac().c_str()); strcat(htmltext, "</td>");
					strcat(htmltext, "<td align=\"left\">"); strcat(htmltext, action->getFunction().c_str()); strcat(htmltext, "</td>");
					strcat(htmltext, "<td>"); strcat(htmltext, action->getTargetValue().c_str()); strcat(htmltext, "</td>");
					strcat(htmltext, "<td>"); strcat(htmltext, action->getLastExectuteTime().c_str()); strcat(htmltext, "</td>");
					strcat(htmltext, "</tr>");
				}
			}
		}

	}
	strcat(htmltext, "</table>");
	strcat(htmltext, "</body></html>");
}
/**
 * Creates the xml for the app
 * <controls>
 *<control name="Csap Nyitasa" description="ontozorendszer inditasa" >
 * <conditions>
 *  <condition devicemac="CC:50:E3:56:9D:E0" property="moisture" operator="LOWER_EQUALS" targetvalue="30.00" />
 * </conditions>
 * <actions>
 *  <action devicemac="68:C6:3A:E9:3E:51" deviceactionname="turn" targetvalue="open" />
 * </actions>
 *</control>
 *</controls>
 *<devices>
 *	<device devicetype="99" name="SHT 35" devicedescription="Jozsi a foeldnedvesseg sensor">
 *		<properties>
 *			<property name="moisture" type="float" value="6386.00" unit="%" />
 *	  </properties>
 *  	<functions>
 *      	<function name="setSleepTime" description="Sets the sleep time in the sensor." command="/sleep/" >
 *  	    	<parameter name="time" description="sleep time in milliseconds" type="int" >
 *					<range min="100" max="100000" default="1000" />
 *				</parameter>
 *				<verification name="sleepTime" />
 *      	</function>
 *	  </functions>
 *	</device>
 *</devices>
 **/
String MyApplication::createStatusXml() {
	String xmlString = "";
	// Controls
		if (controlList.size() > 0) {
			xmlString = xmlString + "<controls>";
			Control *control;
			for (int i = 0; i < controlList.size(); ++i) {
				//  <control name="Csap Nyitasa" description="ontozorendszer inditasa" >
				control = controlList.at(i);
				xmlString = xmlString + "<control name=\"" + control->getName() + "\" description=\"" + control->getDescription() + "\"";
				if (!control->isActive()) {
					xmlString = xmlString + " disabled=\"true\"";
				}
				xmlString = xmlString + ">";
				// Conditions <control name="Csap Nyitasa" description="ontozorendszer inditasa" >
				if (control->getConditionList().size() > 0) {
					//<conditions>
					//<condition devicemac="CC:50:E3:56:9D:E0" property="moisture" operator="LOWER_EQUALS" targetvalue="30.00" />
					//</conditions>
					xmlString = xmlString + "<conditions>";
					Condition *condition;
					for (int j = 0; j < control->getConditionList().size(); ++j) {
						condition = control->getConditionList().at(j);
						xmlString = xmlString + "<condition devicemac=\"" + condition->getDeviceMac() + "\"";
						xmlString = xmlString + " property=\"" + condition->getProperty() + "\"";
						xmlString = xmlString + " operator=\"" + condition->getOperator() + "\"";
						xmlString = xmlString + " targetvalue=\"" + condition->getTargetValue() + "\"/>";
					}
					xmlString = xmlString + "</conditions>";
				}
				LOG.println("xml of conditions successfully generated");
				if (control->getActionList().size() > 0) {
					//<actions>
					//<action devicemac="68:C6:3A:E9:3E:51" deviceactionname="turn" targetvalue="open" />
					//</actions>
					xmlString = xmlString + "<actions>";
					Action *action;
					for (int j = 0; j < control->getActionList().size(); ++j) {
						action = control->getActionList().at(j);
						xmlString = xmlString + "<action devicemac=\"" + action->getDeviceMac() + "\"";
						xmlString = xmlString + " deviceactionname=\"" + action->getFunction() + "\"";
						xmlString = xmlString + " targetvalue=\"" + action->getTargetValue() + "\"";
						xmlString = xmlString + " lastexecuted=\"" + action->getLastExectuteTime() + "\"/>";
					}
					LOG.println("xml of actions successfully generated");
					xmlString = xmlString + "</actions>";
				}
				LOG.println("xml of control successfully generated");
				xmlString = xmlString + "</control>";
			}
			xmlString = xmlString + "</controls>";
		}
		LOG.println("xml of controls successfully generated");
		// Devices
		if (deviceList.size() > 0) {
			xmlString = xmlString + "<devices>";
			Device *device;
			for (int i = 0; i < deviceList.size(); ++i) {
				//<device devicetype="99" name="SHT 35" devicedescription="Jozsi a foeldnedvesseg sensor">
				device = deviceList.at(i);
				xmlString = xmlString + "<device name=\"" + device->getDeviceName() + "\"";
				xmlString = xmlString + " description=\"" + device->getDescription() + "\"";
				xmlString = xmlString + " macaddress=\"" + device->getMacAddress() + "\"";
				xmlString = xmlString + " ipaddress=\"" + device->getIpAddress() + "\"";
				xmlString = xmlString + " type=\"" + device->getDeviceType() + "\"";
				xmlString = xmlString + " lastupdated=\"" + device->getLastUpdated() + "\">";
				// Properties
				if (device->getPropertyNum() > 0) {
					xmlString = xmlString + "<properties>";
					Property *property;
					for (int j = 0; j < device->getPropertyNum(); ++j) {
						//<property name="moisture" type="float" value="6386.00" unit="%" />
						property = device->getPropertyList().at(j);
						xmlString = xmlString + "<property name=\"" + property->getName() + "\"";
						xmlString = xmlString + " type=\"" + property->getType() + "\"";
						xmlString = xmlString + " value=\"" + property->getValue() + "\"";
						xmlString = xmlString + " unit=\"" + property->getUnit() + "\"/>";
					}
					xmlString = xmlString + "</properties>";
				}
				LOG.println("xml of properties successfully generated");
				// Functions
				if (device->getFunctionNum() > 0) {
					xmlString = xmlString + "<functions>";
					Function *function;
					for (int j = 0; j < device->getFunctionNum(); ++j) {
						//<function name="setSleepTime" description="Sets the sleep time in the sensor." command="/sleep/" >
						function = device->getFunctionList().at(j);
						xmlString = xmlString + "<function name=\"" + function->getName() + "\"";
						xmlString = xmlString + " description=\"" + function->getDescription() + "\"";
						xmlString = xmlString + " command=\"" + function->getCommand() + "\">";
						LOG.println("generating xml of function " + function->toString());
						Parameter *parameter = function->getParameter();
						if (parameter != nullptr) {
							//<parameter name="time" description="sleep time in milliseconds" type="int" >
							//	<range min="100" max="100000" default="1000" />
							//</parameter>
							xmlString = xmlString + "<parameter name=\"" + parameter->getName() + "\"";
							xmlString = xmlString + " description=\"" + parameter->getDescription() + "\"";
							xmlString = xmlString + " type=\"" + parameter->getType() + "\">";
							LOG.println("generating xml of parameter " + parameter->toString());
							Range * range = parameter->getRange();
							if (range != nullptr) {
								//<range min="100" max="100000" default="1000" />
								LOG.println("generating xml of Range " + range->toString());
								xmlString = xmlString + "<range min=\"" + range->getMin() + "\"";
								xmlString = xmlString + " max=\"" + range->getMax() + "\"";
								xmlString = xmlString + " default=\"" + range->getDefault() + "\"/>";
							}
							LOG.println("xml of range successfully generated");
							if (parameter->getItemNum() > 0) {
								xmlString = xmlString + "<items>";
								//	<item name="open" default="true" />
								Item *item;
								for (int k = 0; k < parameter->getItemNum(); ++k) {
									item = parameter->getItemList().at(k);
									xmlString = xmlString + "<item value=\"" + item->getValue() + "\"";
									if (item->isDefault()) {
										xmlString = xmlString + " default=\"true\"";
									}
									xmlString = xmlString + "/>";
									LOG.println("generating xml of item " + item->toString());
								}
								xmlString = xmlString + "</items>";
							}
							LOG.println("xml of items successfully generated");
							xmlString = xmlString + "</parameter>";
						}
						xmlString = xmlString + "<verificationproperty name=\"" + function->getVerifyProperty() + "\"/>";
						xmlString = xmlString + "</function>";
					}
					xmlString = xmlString + "</functions>";
					LOG.println("xml of functions successfully generated");
				}
				xmlString = xmlString + "</device>";
			}
			xmlString = xmlString + "</devices>";
			LOG.println("xml of devices successfully generated");
		}
		return xmlString;
}

void MyApplication::updateDeviceList() {
	LOG.println("- updateDeviceList -");
	wifi_sta_list_t wifi_sta_list;
	tcpip_adapter_sta_list_t adapter_sta_list;
	memset(&wifi_sta_list, 0, sizeof(wifi_sta_list));
	memset(&adapter_sta_list, 0, sizeof(adapter_sta_list));
	esp_wifi_ap_get_sta_list(&wifi_sta_list);
	tcpip_adapter_get_sta_list(&wifi_sta_list, &adapter_sta_list);
	if (adapter_sta_list.num > 0) {
		LOG.print(adapter_sta_list.num);
		LOG.print(" device(s) found");
		LOG.println();
		for (int i = 0; i < adapter_sta_list.num; i++) {
			tcpip_adapter_sta_info_t station = adapter_sta_list.sta[i];
			LOG.print("- device ");
			LOG.print(i + 1);
			LOG.print(" -");
			LOG.println();
			char macAddress[20] = "                 ";
			sprintf(macAddress, "%02X:%02X:%02X:%02X:%02X:%02X", station.mac[0], station.mac[1], station.mac[2],
					station.mac[3], station.mac[4], station.mac[5]);
			LOG.print("MAC: ");
			LOG.print(macAddress);
			LOG.print("\nIP: ");
			String ipAddress = ip4addr_ntoa(&(station.ip));
			LOG.println(ipAddress);
			Device *device;
			int oldDevicePos = findDevicePosByMac(String(macAddress));
			if (oldDevicePos == -1) {
				device = new Device(ipAddress, String(macAddress));
				deviceList.push_back(device);
			} else {
				device = deviceList.at(oldDevicePos);
				String oldIpAdress = device->getIpAddress();
				if (!(ipAddress.equals(oldIpAdress))) {
					device->setIpAddress(ipAddress);
				}
			}
			updateDeviceState(device);
		}
	} else {
		LOG.println("No devices found");
	}
}

int MyApplication::findDevicePosByMac(String mac) {
	for (int i = 0; i < deviceList.size(); i++) {
		Device *dev = deviceList.at(i);
		LOG.println("Device mac: " + dev->getMacAddress());
		if (dev->getMacAddress().equals(mac)) {
			LOG.println("device found at position: " + (String) i);
			return i;
		}
	}
	return -1;
}

void MyApplication::findDeviceByMac(String mac) {
	resultFindDeviceByMac = nullptr;
	int devicePos = findDevicePosByMac(mac);
	if (devicePos != -1) {
		resultFindDeviceByMac = deviceList.at(devicePos);
		LOG.println("Device '" + resultFindDeviceByMac->getDescription() + "' found for mac=" + mac);
	}
	else {
		LOG.println("No device found for mac=" + mac);
	}
}

/**
 * Response:
 <!DOCTYPE html><html>
 <head><meta name="viewport" content="width=device-width, initial-scale=1">
 <style>html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}
 .button { background-color: #4CAF50; border: none; color: white; padding: 16px 40px;
 text-decoration: none; font-size: 30px; margin: 2px; cursor: pointer;}
 .button2 {background-color: #555555;}</style></head>
 <body><h1>ESP8266 Wifi Sensor</h1>
 <p>Temperature: nan</p>

 <p>Humidity: nan</p>

 <p>Moisture: 6386.00</p>

 <p>Battery: 2.909</p>
 <p></p>
 <?xml version="1.0" encoding="UTF-8" standalone="yes"?>
 <devicestatus devicetype="99" devicedescription="Jozsi a foeldnedvesseg sensor">
 <valuesstatus>
 <params>
 <param name="tempereture" type="float" value="nan" unit="C" />
 <param name="humidity" type="float" value="nan" unit="%" />
 <param name="moisture" type="float" value="6386.00" unit="%" />
 <param name="battery" type="float" value="2.91" unit="V" />
 </params>
 </valuesstatus>
 </devicestatus>

 </body>
 *
 */
int MyApplication::updateDeviceState(Device *device) {
	HTTPClient sensor;
	int status = WL_IDLE_STATUS;
	String response = "";
	String ipAddress = device->getIpAddress();
	LOG.println("IP-Adress = " + ipAddress);
	if (ipAddress.length() > 0 && sensor.begin("http://" + ipAddress + "/xml/")) {
		sensor.setTimeout(5000);
		LOG.println("GET webservice call of" + device->toString());
		status = sensor.GET();
		String statusStr = "device status = ";
		statusStr += (String) status;
		LOG.println(statusStr);
		if (status == 200) {
			LOG.println(" done.");
			if (sensor.connected()) {
				response = sensor.getString();
				LOG.println("Response: ");
				LOG.println(response);
				sensor.end();
				device->updateFromResponse(response);
				device->setLastupdated(currentTimestamp);
			} else {
				Serial.println("Missing response of " + device->toString());
				return -1;
			}

		} else {
			Serial.println("Device " + device->toString() + " can not called...");
			return -1;
		}
	} else {
		LOG.println("Device " + device->toString() + " is currently not connected...");
		return -1;
	}
}

/**
 *  Executes active cotrols.
 *  Validates conditions and activates actions
 */
/**
 * Checks the defined conditions and executes the associated actions
 **/
void MyApplication::executeControls() {
	LOG.println("Calling method executeControls()");
	Control *control;
	for (int i = 0; i < controlList.size(); ++i) {
		control = controlList.at(i);
		LOG.println();
		LOG.print("Checking of control ");
		LOG.print(i + 1);
		LOG.println();
		if (control->isActive()) {
			if (checkConditions(control)) {
				executeActions(control);
			}
		} else {
			LOG.println("Disabled control found " + control->toString());
		}
	}
}

/**
 * Executes actions of the control.
 * Iterates over the action list of the control
 * Executes the action if the target value is not equal to the valu of the verification Property
 */
void MyApplication::executeActions(Control *control) {
	Action *action;
	Function *function;
//	Device *device;
	Property *property;
	for (int i = 0; i < control->getActionList().size(); ++i) {
		action = control->getActionList().at(i);
		findDeviceByMac(action->getDeviceMac());
		if (resultFindDeviceByMac != nullptr) {
			function = resultFindDeviceByMac->getFunctionForName(action->getFunction());
			String verifyProperty = function->getVerifyProperty();
			property = resultFindDeviceByMac->getProperty(verifyProperty);
			String currentVerificationValue = property->getValue();
			LOG.println("Current value of verifying property " + property->getName() + " : " + property->getValue());
			if (!(action->getTargetValue().equalsIgnoreCase(currentVerificationValue))) {
				executeAction(action, resultFindDeviceByMac, function);
			} else {
				LOG.println(
						"Device already has the same status of " + property->getName() + " (" + action->getTargetValue()
								+ ")");
			}
		} else {
			String str = "Device ist not connected for " + action->toString();
			LOG.println(str);
		}
	}
}
/**
 * Calls service with the function for the action.
 */
void MyApplication::executeAction(Action *action, Device *device, Function *function) {
	HTTPClient client;
	int status = WL_IDLE_STATUS;
	String response;
	String ipAddress = device->getIpAddress();
	String command = function->getCommand();
	String parameter = function->getParameter()->getName();
	String value = action->getTargetValue();
	String url = "http://" + ipAddress + "/" + command + "/?" + parameter + "=" + value;
	LOG.println("calling url " + url);
	client.setTimeout(5000);
	if (client.begin(url)) {
		LOG.println("PUT webservice call of " + device->toString());
			status = client.GET();
			LOG.print(status);
			LOG.println(" done.");
			client.end();
			response.clear();
			device->findPropertyByName(parameter)->setValue(value);
			device->setLastupdated(currentTimestamp);
			action->setLastExectuteTime(currentTimestamp);
//			if (client.connected()) {
//				response = client.getString();
//				LOG.println("Response: ");
//				LOG.println(response);
//				client.end();
//				action->setLastExectuteTime(currentTimestamp);
//				if (response != nullptr && response.length() > 0) {
//					device->updateFromResponse(response);
//					device->setLastupdated(currentTimestamp);
//				}
//			}
	} else {
		LOG.println("Device " + device->getDeviceName() + "is not connected...");
	}

}

/**
 *<controls>
 *	<control name="Szivattyu vezerles" description="Esoviz atszivattyuzasanak vezerlese" >
 *		<conditions>
 *			<condition devicemac="CC:50:E3:56:9D:E0" property="temperature" operator="LOWER_EQUALS" targetvalue="20.00" />
 *		</conditions>
 *		<actions>
 *			<action devicemac="CC:50:E3:56:9D:E0" deviceactionname="setSleepTime" targetvalue="2000" />
 *		</actions>
 *	</control>
 *</controls>
 */
void MyApplication::setControlList(String controlsInput) {
	tinyxml2::XMLDocument xmlDocument;
	const char *xmlData = controlsInput.c_str();
	LOG.println("XMLData: ");
	LOG.println(xmlData);
	if (xmlDocument.Parse(xmlData) == tinyxml2::XML_SUCCESS) {
		parseControls(&xmlDocument);
	} else {
		LOG.println("Error parsing controls");
	}
}

/**
 *<controls>
 *	<control name="Szivattyu vezerles" description="Esoviz atszivattyuzasanak vezerlese" >
 *		<conditions>
 *			<condition devicemac="CC:50:E3:56:9D:E0" property="temperature" operator="LOWER_EQUALS" targetvalue="20.00" />
 *		</conditions>
 *		<actions>
 *			<action devicemac="CC:50:E3:56:9D:E0" deviceactionname="setSleepTime" targetvalue="2000" />
 *		</actions>
 *	</control>
 *</controls>
 */
int MyApplication::parseControls(tinyxml2::XMLDocument *xmlDocument) {
	LOG.println("Calling parseControls() method");
	LOG.println("controls: ");
	tinyxml2::XMLElement *controlsElement = xmlDocument->FirstChildElement("controls");
	if (controlsElement != nullptr) {
		controlList.clear();
		LOG.println(controlsElement->Value());
		tinyxml2::XMLElement *controlElement = controlsElement->FirstChildElement("control");
		int i = 1;
		while (controlElement != nullptr) {
			String title = "control_element_" + (String) i;
			LOG.println(title);
			String name = controlElement->FindAttribute("name")->Value();
			LOG.println("name = " + name);
			Control *control = new Control(controlElement);
			controlList.push_back(control);
			controlElement = controlElement->NextSiblingElement("control");
			i++;
		}
	}
	else {
		LOG.println("No controls found. Update cancelled");
	}
}

bool MyApplication::checkConditions(Control *control) {
	LOG.println("Calling method checkConditions()");
	bool result = true;
	for (int i = 0; i < control->getConditionList().size(); ++i) {
		if (result) {
			Condition *condition = control->getConditionList().at(i);
			LOG.println();
			LOG.print("checking condition ");
			LOG.print(condition->toString());
			LOG.println();
			int devicePos = findDevicePosByMac(condition->getDeviceMac());
			if (devicePos != -1) {
				Device *device = deviceList.at(devicePos);
				LOG.println(device->toString());
				Property *property = device->getProperty(condition->getProperty());
				if (property != nullptr) {
					LOG.println();
					LOG.print("Property: ");
					LOG.print(property->toString());
					LOG.println();
					result = condition->checkCondition(property);
				}
				else {
					LOG.println();
					LOG.print("Property '" + condition->getProperty() + "' of "+ device->toString() +" not found");
					LOG.println();
					result = false;
				}
			} else {
				LOG.println();
				LOG.print("device not found");
				LOG.println();
				return false;
			}
		} else {
			return false;
		}
	}
	return result;
}
void MyApplication::setupTimer() {
	//init and get the time
	configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
	fTimer = new Device();
	fTimer->setDeviceName("TIMER");
	fTimer->setDescription("TIMER");
	fTimer->setDeviceType(1);
	fTimer->setIpAddress("TIMER");
	fTimer->setMacAddress("TIMER");
	Property * year = new Property();
	year->setName("year");
	year->setType("int");
	fTimer->setProperty(year);
	Property * month = new Property();
	month->setName("month");
	month->setType("int");
	fTimer->setProperty(month);
	Property * dayOfMonth = new Property();
	dayOfMonth->setName("day_of_month");
	dayOfMonth->setType("int");
	fTimer->setProperty(dayOfMonth);
	Property * hourOfDay = new Property();
	hourOfDay->setName("hour_of_day");
	hourOfDay->setType("int");
	fTimer->setProperty(hourOfDay);
	Property * minOfHour = new Property();
	minOfHour->setName("min_of_hour");
	minOfHour->setType("int");
	fTimer->setProperty(minOfHour);
	Property * secOfMin = new Property();
	secOfMin->setName("sec_of_min");
	secOfMin->setType("int");
	fTimer->setProperty(secOfMin);
	deviceList.push_back(fTimer);
}
void MyApplication::updateTimer() {
	  struct tm timeinfo;
	  if(!getLocalTime(&timeinfo)){
		Serial.println("Failed to obtain time");
		return;
	  }
	  Property* yearProp = fTimer->getProperty(CONST_TIMER_YEAR);
	  String yearStr = String(1900 + timeinfo.tm_year);
	  yearProp->setValue(yearStr);
	  Property* monthProp = fTimer->getProperty(CONST_TIMER_MONTH);
	  String monthStr = String(1 + timeinfo.tm_mon);
	  monthProp->setValue(monthStr);
	  Property* dayProp = fTimer->getProperty(CONST_TIMER_DAY_OF_MONTH);
	  String dayStr = String(timeinfo.tm_mday);
	  dayProp->setValue(dayStr);
  	  Property* hourOfDayProp = fTimer->getProperty(CONST_TIMER_HOUR_OF_DAY);
	  String hourOfDayStr = String(timeinfo.tm_hour);
	  hourOfDayProp->setValue(hourOfDayStr);
  	  Property* minOfHourProp = fTimer->getProperty(CONST_TIMER_MIN_OF_HOUR);
	  String minOfHourStr = String(timeinfo.tm_min);
	  minOfHourProp->setValue(minOfHourStr);
  	  Property* secOfMinProp = fTimer->getProperty(CONST_TIMER_SEC_OF_MIN);
	  String secOfMinStr = String(timeinfo.tm_sec);
	  secOfMinProp->setValue(secOfMinStr);
	  String timestampStr = "";
	  timestampStr  = (String) yearStr + "-" + monthStr + "-" + dayStr + " " + hourOfDayStr + ":" + minOfHourStr + ":" + secOfMinStr;
	  if (timestampStr.equals(currentTimestamp)) {
		  LOG.println("Timer isn't changed since last iteration. Resetting...");
		  restartESP();
	  }
	  currentTimestamp = timestampStr;
	  LOG.println("The current time is: " + currentTimestamp);
	  if (startupTime.equals("")) {
		startupTime = currentTimestamp;
	  }

	  if (minOfHourStr.equals("59")) {
		  updateDns();
	  }
}

void MyApplication::updateDns() {
	LOG.println("updatig local IP on DNS server");
	HTTPClient client;
	int status = WL_IDLE_STATUS;
	String response;
	client.setTimeout(5000);
	if (client.begin(updateDnsUrl)) {
		LOG.println("Webservice call of " + (String) updateDnsUrl);
			status = client.GET();
			LOG.print(status);
			LOG.println(" done.");
			client.end();
	} else {
		LOG.println("Updating DNS falied...");
	}

}

String MyApplication::getHtmlText() {
	return htmltext;
}

void MyApplication::saveDataToEeprom() {
	// Mount SPIFFS file system
	  if (!SPIFFS.begin(true)) {
	    Serial.println("An error occurred while mounting SPIFFS.");
	    return;
	  }

	  // Open file for writing
	  File file = SPIFFS.open("/backup.xml", "w"); // @suppress("Abstract class cannot be instantiated")
	  if (!file) {
	      Serial.println("Failed to open file for writing");
	      return;
	  }

	  // Write data to file
	  String statusXML = createStatusXml();
	  int beginIndex = 0;
	  int endIndex = statusXML.indexOf("<devices>");
	  if(endIndex > -1) {
		  statusXML = statusXML.substring(beginIndex, endIndex);
	  }
	  LOG.println("Data to save: \n" + statusXML);
	  file.print(statusXML);

	  // Close file
	  file.close();
	  SPIFFS.end();

	//String data = "saved data";
	//EEPROM.put(0, data.c_str());
}

void MyApplication::readDataFromEeprom() {
	// Mount SPIFFS file system
	  if (!SPIFFS.begin(true)) {
	    Serial.println("An error occurred while mounting SPIFFS.");
	    return;
	  }
	// Open file for reading
	File file = SPIFFS.open("/backup.xml", "r"); // @suppress("Abstract class cannot be instantiated")
	if (!file) {
	    Serial.println("Failed to open file for reading");
	    return;
	}

	// Read data from file
	String controlsInput = file.readString();
	// Close file
	file.close();
	Serial.println("Stored control list: ");
	Serial.println(controlsInput);
	if (controlsInput != NULL && controlsInput.length() > 0) {
		setControlList(controlsInput);
	}
	else{
		Serial.println("No stored control list found.");
	}
	//String data = (String) EEPROM.read(0);
	SPIFFS.end();
}

void MyApplication::restartESP() {
	LOG.println("Restart to free memory...");
	ESP.restart();
}
