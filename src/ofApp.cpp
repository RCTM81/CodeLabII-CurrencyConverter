
#include "ofApp.h"
#include <cmath>
#include <iostream>
#include <string>
#include <winhttp.h>

#pragma comment(lib, "winhttp.lib")

namespace {

bool downloadRates(const std::string & apiKey,
	std::string & body,
	std::string & error) {

	HINTERNET session = WinHttpOpen(
		L"CurrencyConverterGUI/1.0",
		WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
		WINHTTP_NO_PROXY_NAME,
		WINHTTP_NO_PROXY_BYPASS, 0);

	if (!session) {
		error = "Cannot initialise Windows HTTP";
		return false;
	}

	WinHttpSetTimeouts(session, 5000, 5000, 5000, 10000);

	HINTERNET connection = WinHttpConnect(
		session,
		L"api.freecurrencyapi.com",
		INTERNET_DEFAULT_HTTPS_PORT, 0);

	if (!connection) {
		error = "Cannot connect to API host";
		WinHttpCloseHandle(session);
		return false;
	}

	HINTERNET request = WinHttpOpenRequest(
		connection, L"GET",
		L"/v1/latest?base_currency=GBP&currencies=EUR,USD",
		nullptr, WINHTTP_NO_REFERER,
		WINHTTP_DEFAULT_ACCEPT_TYPES,
		WINHTTP_FLAG_SECURE);

	if (!request) {
		error = "Cannot create HTTPS request";
		WinHttpCloseHandle(connection);
		WinHttpCloseHandle(session);
		return false;
	}

	std::wstring header = L"apikey: ";
	header.append(apiKey.begin(), apiKey.end());

	BOOL ok = WinHttpAddRequestHeaders(
		request, header.c_str(),
		static_cast<DWORD>(-1L),
		WINHTTP_ADDREQ_FLAG_ADD);

	if (ok) {
		ok = WinHttpSendRequest(
			request, WINHTTP_NO_ADDITIONAL_HEADERS,
			0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0);
	}

	if (ok) {
		ok = WinHttpReceiveResponse(request, nullptr);
	}

	DWORD status = 0;
	DWORD statusSize = sizeof(status);

	if (ok) {
		ok = WinHttpQueryHeaders(
			request,
			WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
			WINHTTP_HEADER_NAME_BY_INDEX,
			&status, &statusSize,
			WINHTTP_NO_HEADER_INDEX);
	}

	if (ok && status == 200) {
		while (true) {
			char buffer[4096];
			DWORD bytesRead = 0;

			if (!WinHttpReadData(
					request, buffer, sizeof(buffer), &bytesRead)) {
				ok = FALSE;
				break;
			}

			if (bytesRead == 0) break;

			body.append(buffer, bytesRead);

			if (body.size() > 1024 * 1024) {
				ok = FALSE;
				error = "API response too large";
				break;
			}
		}
	} else if (ok) {
		error = "API returned HTTP " + std::to_string(status);
		ok = FALSE;
	}

	if (!ok && error.empty()) {
		error = "Windows HTTPS error " + std::to_string(GetLastError());
	}

	WinHttpCloseHandle(request);
	WinHttpCloseHandle(connection);
	WinHttpCloseHandle(session);

	return ok && !body.empty();
}

}

//--------------------------------------------------------------
void ofApp::setup() {

	
    titleFont.load("arialbd.ttf", 24, true, true);
	labelFont.load("arial.ttf", 15, true, true);
	amountFont.load("arialbd.ttf", 30, true, true);


	ofSetWindowTitle("Currency Converter - GBP to EUR / USD");
	ofSetWindowShape(800, 550);

	ratesLoaded = false;
	euroRate = 0.0;
	dollarRate = 0.0;

	ofBuffer keyFile = ofBufferFromFile("api_key.txt");
	std::string apiKey = ofTrim(keyFile.getText());

	if (apiKey.empty()) {
		apiStatus = "Missing API key in bin/data/api_key.txt";
		std::cout << apiStatus << std::endl;
		return;
	}

	apiStatus = "Connecting to FreeCurrencyAPI...";

	std::string body, error;

	if (!downloadRates(apiKey, body, error)) {
		apiStatus = "Connection failed: " + error;
		std::cout << apiStatus << std::endl;
		return;
	}

	try {
		ofJson json = ofJson::parse(body);

		double eur = json.at("data").at("EUR").get<double>();
		double usd = json.at("data").at("USD").get<double>();

		if (!std::isfinite(eur) || !std::isfinite(usd) || eur <= 0 || usd <= 0) {
			apiStatus = "Invalid exchange rates received";
			return;
		}

		euroRate = eur;
		dollarRate = usd;

		ratesLoaded = true;
		apiStatus = "Live exchange rates loaded";

		std::cout << apiStatus
				  << " | EUR " << euroRate
				  << " | USD " << dollarRate << std::endl;

	} catch (const std::exception & ex) {
		apiStatus = "Could not read API exchange rates";
		std::cout << apiStatus << ": "
				  << ex.what() << std::endl;
	}
}

//--------------------------------------------------------------
void ofApp::update() {
}


	
void ofApp::draw() {

		ofBackground(16, 24, 39);

		// Helper for larger text
		auto drawText = [](const std::string & text,
							float x, float y, float scale) {
			ofPushMatrix();
			ofTranslate(x, y);
			ofScale(scale, scale);
			ofDrawBitmapString(text, 0, 0);
			ofPopMatrix();
		};

		
        // Header icon
		ofSetColor(38, 56, 82);
		ofDrawRectRounded(45, 30, 55, 55, 12);

		// Green exchange arrows
		ofSetColor(110, 231, 183);
		ofSetLineWidth(3);

		// Right arrow
		ofDrawLine(57, 48, 87, 48);
		ofDrawLine(80, 42, 87, 48);
		ofDrawLine(80, 54, 87, 48);

		// Left arrow
		ofDrawLine(87, 67, 57, 67);
		ofDrawLine(64, 61, 57, 67);
		ofDrawLine(64, 73, 57, 67);

		ofSetLineWidth(1);


		// Main title
		ofSetColor(255);
		titleFont.drawString("Currency Converter", 120, 60);

		ofSetColor(160, 175, 195);
		drawText("LIVE EXCHANGE RATES", 120, 78, 1.0);

		// Connection status
		if (ratesLoaded) {
			ofSetColor(35, 90, 75);
			ofDrawRectRounded(625, 38, 130, 32, 12);

			ofSetColor(110, 231, 183);
			drawText("Connected", 640, 59, 1.1);
		} else {
			ofSetColor(220, 120, 100);
			drawText("Offline", 640, 59, 1.1);
		}

		// GBP amount card
		ofSetColor(29, 41, 59);
		ofDrawRectRounded(45, 110, 710, 95, 16);

		ofSetColor(170, 185, 205);
		labelFont.drawString("Amount to convert", 65, 137);

		ofSetColor(255);
		amountFont.drawString(
			amountText.empty() ? "0.00" : amountText,
			65, 185);

		// Base currency selection buttons
		std::string baseNames[3] = { "GBP", "EUR", "USD" };

		for (int i = 0; i < 3; i++) {
			int x = 510 + i * 78;

			if (baseChoice == i) {
				ofSetColor(36, 91, 85);
			} else {
				ofSetColor(38, 56, 82);
			}

			ofDrawRectRounded(x, 150, 70, 40, 8);

			ofSetColor(baseChoice == i
					? ofColor(110, 231, 183)
					: ofColor(255));

			labelFont.drawString(baseNames[i], x + 12, 177);
		}

		// Direction arrow
		ofSetColor(110, 231, 183);

		ofSetColor(110, 231, 183);
		ofSetLineWidth(3);

		ofDrawLine(400, 218, 400, 238);
		ofDrawLine(392, 230, 400, 238);
		ofDrawLine(408, 230, 400, 238);

		ofSetLineWidth(1);


		// Currency selection label
		ofSetColor(170, 185, 205);
		labelFont.drawString("Convert to", 45, 260);

		// Automatic target currency selection
		int firstTarget = (baseChoice == 0) ? 1 : 0;
		int secondTarget = (baseChoice == 2) ? 1 : 2;

		std::string currencyNames[3] = {
			"GBP - Pound",
			"EUR - Euro",
			"USD - Dollar"
		};

		// Prevent selecting the same currency
		if (choice == baseChoice) {
			choice = firstTarget;
		}

		// First target button
		ofSetColor(choice == firstTarget
				? ofColor(36, 91, 85)
				: ofColor(29, 41, 59));

		ofDrawRectRounded(45, 278, 345, 55, 12);

		ofSetColor(choice == firstTarget
				? ofColor(110, 231, 183)
				: ofColor(255));

		labelFont.drawString(
			currencyNames[firstTarget], 110, 313);

		// Second target button
		ofSetColor(choice == secondTarget
				? ofColor(36, 91, 85)
				: ofColor(29, 41, 59));

		ofDrawRectRounded(410, 278, 345, 55, 12);

		ofSetColor(choice == secondTarget
				? ofColor(110, 231, 183)
				: ofColor(255));

		labelFont.drawString(
			currencyNames[secondTarget], 465, 313);

		// Result card
		ofSetColor(29, 41, 59);
		ofDrawRectRounded(45, 352, 710, 130, 16);

		ofSetColor(170, 185, 205);
        labelFont.drawString("Converted amount", 65, 385);


		if (ratesLoaded) {
			double rates[3] = { 1.0, euroRate, dollarRate };
			double rate = rates[choice] / rates[baseChoice];
			result = amount * rate;

			std::string currencies[3] = { "GBP", "EUR", "USD" };
			std::string currency = currencies[choice];
			std::string baseCurrency = currencies[baseChoice];

			ofSetColor(110, 231, 183);
            amountFont.drawString(
				ofToString(result, 2) + " " + currency,
				65, 430);


			ofSetColor(170, 185, 205);
			labelFont.drawString(
				"1 " + baseCurrency + " = " + ofToString(rate, 4) + " " + currency,
				65, 458);

		} else {
			ofSetColor(255, 160, 140);
			drawText("Exchange rates unavailable",
				65, 425, 1.5);
		}

		// Footer
		ofSetColor(160, 175, 195);

		labelFont.drawString(
			"E / U: select currency    C: clear    R: refresh",
			140, 520);
}

	//--------------------------------------------------------------
void ofApp::keyPressed(int key) {

	if (key == 'e' || key == 'E') {
		choice = 1;
		return;
	}

	if (key == 'u' || key == 'U') {
		choice = 2;
		return;
	}

	if (key == 'r' || key == 'R') {
		setup();
		return;
	}

	if (key == 'c' || key == 'C') {
		amountText.clear();
		amount = 0;
		return;
	}

	if (key >= '0' && key <= '9' && amountText.size() < 14) {
		amountText += static_cast<char>(key);
	} else if (key == '.' && amountText.find('.') == std::string::npos) {
		amountText += '.';
	} else if (key == OF_KEY_BACKSPACE && !amountText.empty()) {
		amountText.pop_back();
	}

	if (amountText.empty() || amountText == ".") {
		amount = 0;
	} else {
		try {
			amount = std::stod(amountText);
		} catch (...) {
			amount = 0;
		}
	}
}

//--------------------------------------------------------------
void ofApp::keyReleased(int key) { }
void ofApp::mouseMoved(int x, int y) { }
void ofApp::mouseDragged(int x, int y, int button) { }

void ofApp::mousePressed(int x, int y, int button) {

	// Base currency - GBP
	if (x >= 510 && x <= 580 && y >= 150 && y <= 190) {
		baseChoice = 0;
	}

	// Base currency - EUR
	if (x >= 588 && x <= 658 && y >= 150 && y <= 190) {
		baseChoice = 1;
	}

	// Base currency - USD
	if (x >= 666 && x <= 736 && y >= 150 && y <= 190) {
		baseChoice = 2;
	}

	// First target button
	if (x >= 45 && x <= 390 && y >= 278 && y <= 333) {
		choice = (baseChoice == 0) ? 1 : 0;
	}

	// Second target button
	if (x >= 410 && x <= 755 && y >= 278 && y <= 333) {
		choice = (baseChoice == 2) ? 1 : 2;
	}
}

void ofApp::mouseReleased(int x, int y, int button) { }
void ofApp::mouseEntered(int x, int y) { }
void ofApp::mouseExited(int x, int y) { }
void ofApp::windowResized(int w, int h) { }
void ofApp::gotMessage(ofMessage msg) { }
void ofApp::dragEvent(ofDragInfo dragInfo) { }
