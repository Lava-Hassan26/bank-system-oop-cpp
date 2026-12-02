#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include "clsString.h"

using namespace std;

class clsCurrency
{
private:
	enum enMode { EmptyMode, UpdateMode };
	enMode _mode;

	string _country = "";
	string _currencyCode = "";
	string _currencyName = "";
	double _rate = 0.0;

	static string _ConvertCurrencyObjectToLine(clsCurrency currency, string delim = "#//#")
	{
		string line = "";
		line += currency._country + delim;
		line += clsString::UpperAllLetters(currency._currencyCode) + delim;
		line += clsString::UpperAllLetters(currency._currencyName) + delim;
		line += to_string(currency._rate);

		return line;
	}

	static clsCurrency _ConvertLineToCurrencyObject(string dataLine, string delim = "#//#")
	{
		if (dataLine.empty())
			return _GetEmptyCurrencyObject();

		vector<string> vCurrency = clsString::SplitString(dataLine, delim);

		if (vCurrency.size() < 4)
			return _GetEmptyCurrencyObject();

		return clsCurrency(enMode::UpdateMode, vCurrency[0], vCurrency[1], vCurrency[2], stod(vCurrency[3]));
	}

	static vector<clsCurrency> _LoadCurrenciesFromFile(string fileName = "Currencies.txt", string delim = "#//#")
	{
		vector<clsCurrency> vCurrencies;

		fstream currenciesFile;
		currenciesFile.open(fileName, ios::in);

		if (currenciesFile.is_open())
		{
			string line = "";

			while (getline(currenciesFile, line))
			{
				clsCurrency currency = _ConvertLineToCurrencyObject(line, delim);
				if (!currency.IsEmpty())
					vCurrencies.push_back(currency);
			}
			currenciesFile.close();
		}
		return vCurrencies;
	}

	static void _SaveCurrenciesToFile(vector<clsCurrency> vCurrencies, string fileName = "Currencies.txt", string delim = "#//#")
	{
		fstream currenciesFile;
		currenciesFile.open(fileName, ios::out);

		if (currenciesFile.is_open())
		{
			string line = "";
			for (clsCurrency& currency : vCurrencies)
			{
				line = _ConvertCurrencyObjectToLine(currency, delim);
				currenciesFile << line << endl;
			}
			currenciesFile.close();
		}
	}

	void  _Update()
	{
		vector<clsCurrency> vCurrencies = _LoadCurrenciesFromFile();

		for (clsCurrency& currency : vCurrencies)
		{
			if (clsString::UpperAllLetters(currency._currencyCode) == clsString::UpperAllLetters(this->_currencyCode))
			{
				currency = *this;
				break;
			}
		}
		_SaveCurrenciesToFile(vCurrencies);
	}

	static clsCurrency _GetEmptyCurrencyObject()
	{
		return clsCurrency(enMode::EmptyMode, "", "", "", 0.0);
	}
	
public:
	clsCurrency(enMode mode, string country, string currencyCode, string currencyName, double rate)
	{
		_mode = mode;
		_country = country;
		_currencyCode = currencyCode;
		_currencyName = currencyName;
		_rate = rate;
	}

	bool IsEmpty()
	{
		return _mode == enMode::EmptyMode;
	}

	string GetCountry()
	{
		return _country;
	}

	string GetCurrencyCode()
	{
		return _currencyCode;
	}

	string GetCurrencyName()
	{
		return _currencyName;
	}

	void UpdateRate(double rate)
	{
		_rate = rate;
		_Update();
	}

	double GetRate()
	{
		return _rate;
	}

	static clsCurrency FindByCode(string currencyCode)
	{
		currencyCode = clsString::UpperAllLetters(currencyCode);
		vector<clsCurrency> vCurrencies = _LoadCurrenciesFromFile();

		for (clsCurrency& currency : vCurrencies)
		{
			if (clsString::UpperAllLetters(currency._currencyCode) == currencyCode)
				return currency;
		}
		return _GetEmptyCurrencyObject();
	}

	static clsCurrency FindByCountry(string country)
	{
		country = clsString::UpperAllLetters(country);

		vector<clsCurrency> vCurrencies = _LoadCurrenciesFromFile();

		for (clsCurrency& currency : vCurrencies)
		{
			if (clsString::UpperAllLetters(currency._country) == country)
				return currency;
		}
		return _GetEmptyCurrencyObject();
	}

	static bool IsCurrencyExist(string currencyCode)
	{
		clsCurrency currency = FindByCode(currencyCode);

		return !currency.IsEmpty();
	}

	static vector<clsCurrency> GetCurrenciesList()
	{
		return _LoadCurrenciesFromFile();
	}

	double ConvertToUSD(double amount)
	{
		return amount / GetRate();
	}

	double ConvertToAnotherCurrency(double amount, clsCurrency currencyTo)
	{
		if (clsString::UpperAllLetters(currencyTo.GetCurrencyCode()) == "USD")
			return ConvertToUSD(amount);

		return ConvertToUSD(amount) * currencyTo.GetRate();
	}
};