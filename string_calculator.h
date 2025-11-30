#ifndef STRING_CALCULATOR_H
#define STRING_CALCULATOR_H

#include <string>
#include <string_view>

namespace StringCalculator
{
	constexpr std::string_view g_numbers{ "0123456789." };
	constexpr std::string_view g_numbersParentheses{ "0123456789.()" };
	constexpr std::string_view g_everything{ "0123456789.()^*/:+-" }; // everything that can be included into string
	constexpr std::string_view g_pi{ "3.1415926536" };

	bool isANumber(char ch);
	bool isANumberOrParentheses(char ch);
	bool isCharAcceptable(char ch);
	void doOperation(std::string& str);
	std::string_view createOperationView(std::string_view str, size_t opPos);
	void doOperationAtPos(std::string& str, size_t opPos);
	size_t findOperator(std::string_view str);
	void solveExpression(std::string& str);
	void solveExpressionWithParentheses(std::string& str);
	void solveSquareRoot(std::string& str);
	void insertPi(std::string& str);


	void eraseSpaces(std::string& str);
	void putStarNearParentheses(std::string& str);
	void eraseEmptyParentheses(std::string& str);
	void makeLowercase(std::string& str);
	void reformString(std::string& str);

	bool areParenthesesGood(std::string_view str);
	bool areOperatorsGood(std::string_view str);
	bool containsMiscChars(std::string_view str);
	bool isStringGood(std::string_view str);
	bool checkUserExit(std::string_view str);
}

#endif