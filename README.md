# Currency Converter GUI

## Project Overview

This Currency Converter was developed for the CodeLab II Data Driven App assessment using C++, openFrameworks and Visual Studio 2026.

The application uses FreeCurrencyAPI to retrieve live exchange rates and convert between different currencies.

## Features

- Convert between GBP, EUR and USD.
- Live exchange rates using FreeCurrencyAPI.
- Interactive graphical user interface.
- Currency selection using mouse buttons.
- Keyboard input for numerical amounts.
- Automatic currency conversion.
- Clear the amount by pressing C.
- Refresh exchange rates by pressing R.
- Input validation and API connection error handling.

## Technologies Used

- C++
- openFrameworks
- Visual Studio 2026
- FreeCurrencyAPI
- Windows WinHTTP
- Git and GitHub

## Installation and Setup

1. Download or clone this repository.
2. Install openFrameworks and Visual Studio with C++ support.
3. Place the project inside the openFrameworks apps/myApps folder.
4. Open CurrencyConverterGUI.sln in Visual Studio.
5. Obtain an API key from https://freecurrencyapi.com/
6. Create a file called api_key.txt inside the bin/data folder.
7. Paste your API key into this file.
8. Copy arial.ttf and arialbd.ttf from your licensed Windows fonts into the bin/data folder.
9. Build and run the application.

## Security

The API key is stored locally and excluded from GitHub using the .gitignore file to protect private credentials.

## Assessment

This project was developed for educational purposes as part of the CodeLab II module.
