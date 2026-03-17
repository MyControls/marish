#include "MyApplication.h"
#include "Arduino.h"
#include "Logger.h"
#include "ESPAsyncWebServer.h"

MyApplication app;
TaskHandle_t Task1;
//WiFiServer * fServer = new WiFiServer(80);
AsyncWebServer webServer(8888);
struct timeval currentTime;
long lastIterTime = 0;
const char *ssid = "DIGI_f98730";
const char *password = "8739c9b7";
//const char *ssid = "Telekom-558f7f-2.4GHz";
//const char *password = "9EPQG35A6D54";

void setup() {
	Serial.begin(115200);
	startServer();
	app.setup();
	LOG.println("startServer() method finished");
	//xTaskCreatePinnedToCore(manageWifiServer, "Task1", 1000, NULL, 1, &Task1, 1);
}

void loop() {
	gettimeofday(&currentTime, NULL);
	long currentSec = currentTime.tv_sec;
	long difference = currentSec - lastIterTime;
	if (difference >= 5) {
		app.doIteration();
		lastIterTime = currentSec;
	}
//	manageRequests();
}

void startServer() {
	LOG.print("Connecting to ");
	LOG.println(ssid);
	WiFi.begin(ssid, password);
	while (WiFi.status() != WL_CONNECTED) {
		sleep(1);
		LOG.print(".");
	}
	// Print local IP address and start web server
	LOG.println();
	LOG.println("***************");
	LOG.println("WiFi connected.");
	LOG.println("IP address: ");
	LOG.println(WiFi.localIP());
	LOG.println("***************");
	webServer.on("/status", HTTP_GET, [](AsyncWebServerRequest *request) {
		LOG.println("GET status request received.");
		app.createStatusHtml();
//		LOG.println("---HtmlText---");
//		LOG.println(app.getHtmlText());
		request->send_P(200, "text/html", app.getHtmlText().c_str());
	});

	webServer.on("/statusxml", HTTP_GET, [](AsyncWebServerRequest *request) {
		LOG.println("GET status request received.");
		request->send_P(200, "xml", app.createStatusXml().c_str());
	});

	webServer.on(
	    "/controls",
	    HTTP_POST,
	    [](AsyncWebServerRequest * request){
			LOG.println("...onRequest...");
			LOG.println("POST controls request received.");
			AsyncWebHeader * param = request->getHeader("controls");
			if(param != nullptr) {
				String controlsInput = param->value();
				LOG.println("xml-Param: " + controlsInput);
				app.setControlList(controlsInput);
				app.saveDataToEeprom();
			}
			else {
				LOG.println("xml-Param is null");
			}
			request->send_P(200, "text/html", "OK");
		},
		NULL,
	    [](AsyncWebServerRequest * request, uint8_t *data, size_t len, size_t index, size_t total) {
			LOG.println("...onBody...");
			LOG.println("POST controls request received.");

	      for (size_t i = 0; i < len; i++) {
	        Serial.write(data[i]);
	      }

	      Serial.println();

	      request->send(200);
	  });

	webServer.begin();
//	fServer->begin();
}

//void manageRequests(){
//	//	LOG.println("calling displayStatus() method");
//		WiFiClient client = fServer->available();
//		if (client) {
//			LOG.println("client available");
//			String request = "";
//			String currentLine = "";
//			while (client.connected()) {
//				if (client.available()) {
//					char c = client.read();
//					Serial.write(c);
//					request += c;
//					if (c == '\n') {
//						if (currentLine.length() == 0) {
//							break;
//						} else {
//							currentLine = "";
//						}
//					} else if (c != '\r') {
//						currentLine += c;
//					}
//				}
//			}
//			Serial.println("Request: " + request);
//			if (request.indexOf("POST /controls/?xml=") >= 0) {
//				    int pos = request.indexOf("=") + 1;
//				    int endpos = request.indexOf(" ", pos);
//				    String xml = request.substring(pos, endpos);
//				    ESP_LOGI(TAG, "xml: %s", xml);
////				    LOG.println("xml: " + xml);
//					app.setControlList(xml);
//			}
//			else if(request.indexOf("GET /status") >= 0) {
//				displayStatus(client);
//			}
//			client.stop();
//			LOG.println("Client disconnected.");
//		}
//	//	LOG.println("No webservice call received");
//
//}

void displayStatus(WiFiClient client) {
	app.createStatusHtml();
	String htmltext = app.getHtmlText();
//		String htmltext = "<!DOCTYPE html><html><head><title>Example</title></head><body><table cellpadding=\"6\"><tr bgcolor=\"lightgrey\"><th colspan=\"6\"><FONT SIZE=\"6\">ESP32 Webservice</th></table></body></html>";
	LOG.println("htmltext: " + htmltext);
	client.println(htmltext);
	client.println();
}

