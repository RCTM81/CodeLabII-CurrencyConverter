#pragma once

#include "ofMain.h"

class ofApp : public ofBaseApp{

	public:
	    ofTrueTypeFont titleFont;
	    ofTrueTypeFont labelFont;
	    ofTrueTypeFont amountFont;
		void setup();
		void update();
		void draw();

		void keyPressed(int key);
		void keyReleased(int key);
		void mouseMoved(int x, int y );
		void mouseDragged(int x, int y, int button);
		void mousePressed(int x, int y, int button);
		void mouseReleased(int x, int y, int button);
		void mouseEntered(int x, int y);
		void mouseExited(int x, int y);
		void windowResized(int w, int h);
		void dragEvent(ofDragInfo dragInfo);
        void gotMessage(ofMessage msg);

		// Variables for the currency converter
		double amount = 0;
		double result = 0;
		int choice = 1;
		int baseChoice = 0;

		
    // Live exchange rates from FreeCurrencyAPI
		double euroRate = 0.0;
		double dollarRate = 0.0;

		// API connection information
		bool ratesLoaded = false;
		std::string apiStatus = "Waiting for API connection";


		// Store the amount typed by the user
		string amountText = "";
};

		

