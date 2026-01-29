#include <iostream>
#include <string>
#include <string_view>
#include <cassert>
#include <cmath>
#include <cctype>
#include "string_calculator.h"

namespace StringCalculator
{
	// if you notice that there's an inconsistency in using iterators and size_t variables as iterators
	// you are right. but at this point i'm too lazy to fix anything. just assume those are iterators
	// and please don't use this for real applications
	// it's just a bunch of if statements with messy logic

	// ------------MAIN LOGIC------------ //

	// returns true if passed character is contained inside g_numbers global variable and false otherwise
	bool isANumber(char ch)
	{
		return !(g_numbers.find_first_of(ch) == g_numbers.npos);
	}

	// returns true if passed character is contained inside g_numbersParentheses global variable and false otherwise
	bool isANumberOrParentheses(char ch)
	{
		return !(g_numbersParentheses.find_first_of(ch) == g_numbersParentheses.npos);
	}

	// returns true if passed character is contained inside g_everything global variable and false otherwise
	bool isCharAcceptable(char ch)
	{
		return !(g_everything.find_first_of(ch) == g_everything.npos);
	}

	// solves a single operation from a string and overwrites that string with the answer
	void doOperation(std::string& str)
	{
		assert((str.find_first_of('(') == str.npos) && "passed string with parentheses");

		size_t pos{};
		while (str.at(pos) == '-')
		{
			++pos;
		}
		while (isANumber(str.at(pos)))
		{
			++pos;
		}
		// the pos at this point is at the operator
		
		// handle cases like "---99+99"
		if (pos != 1 && !isANumber(str.at(1)))
			//     1 here because of "9+9"^
			//                            1 here to check if second character is an operator
		{
			size_t i{ 1 };
			while (!isANumber(str.at(i + 1)))
				//                     + 1 so it stops at a sign
			{
				++i;
			}
			if ((i + 1) % 2 == 0)
			{
				str.erase(0, i + 1);
				pos -= i + 1;
			}
			else
			{
				str.erase(0, i);
				pos -= i;             // i don't know how this even works at this point
			}
		}

		// handle cases like 99+---99
		if (str.size() - 3 > pos && !isANumber(str.at(pos + 2)))
		{
			size_t i{ pos + 2 };
			while (!isANumber(str.at(i + 1)))
				//                     + 1 so it stops at a sign
			{
				++i;
			}
			if ((i - pos) % 2 == 0)
				str.erase(pos + 1, i - pos);
			else
				str.erase(pos + 2, --i - pos);
			//                     /\ i'm not sure why this is required in order to not erase the number
		}

		double a{ std::stod(str.substr(0, pos)) };
		double b{ std::stod(str.substr(pos + 1, str.size() - pos)) };
		//                                 + 1 so it doesn't return the operator
		double result{};
		switch (str.at(pos))
		{
		case '^':
			result = std::pow(a, b);
			break;
		case '*':
			result = a * b;
			break;
		case '/':
		case ':':
			result = a / b;
			break;
		case '+':
			result = a + b;
			break;
		case '-': 
			result = a - b;
			break;
		default:
			std::abort();
		}
		str = std::to_string(result);
	}

	// creates a string_view of operator (with selected position) and two operands near it in a supplied string
	// e. g.: "-24+2*-3+43" (with opPos 5) -> "2*-3"
	std::string_view createOperationView(std::string_view str, size_t opPos)
	{
		assert((str.find_first_of('(') == str.npos) && "passed string with parentheses");
		assert(!isANumber(str.at(opPos)) && "position of operator is incorrect");

		size_t begin{ opPos - 1 };
		size_t end{ opPos + 1 };

		// handle begin
		while (isANumber(str.at(begin)) && (begin > 0))
		{
			--begin;
		}
		while (begin != 0 && !isANumber(str.at(begin - 1)))
		{
			--begin;
		}
		if (begin != 0)
			str.remove_prefix(begin + 1);

		// handle end
		end -= begin;                     // keep the end alligned, since we potentially removed a couple of
		                                  // characters from the start of the string
		while (end != str.size() && str.at(end) == '-')
			//                   /\
			// look at this peculiar black magic with operator&& not evaluating right operand if left is false
			// otherwise the program would crash here if end == str.size()
			// this is very stupid, but it works
			// spoiler: there's a lot more of it later in the code
		{
			++end;
		}
		while (end != str.size() && isANumber(str.at(end)))
		{
			++end;
		}
		str.remove_suffix(str.size() - end);
		
		return str;
	}

	// solves one operation at position of operator and replaces two operands with a result
	void doOperationAtPos(std::string& str, size_t opPos)
	{
		assert(!isANumber(str.at(opPos)) && "position of operator is incorrect");

		std::string operation{ createOperationView(str, opPos) };
		// don't know if temporary string is fine

		--opPos;
		while (isANumber(str.at(opPos)) && (opPos > 0))
		{
			--opPos;
		}
		while (opPos != 0 && !isANumber(str.at(opPos - 1)))
		{
			--opPos;
		}
		if (opPos != 0)
			++opPos;      // increment so it's on a number
		str.erase(opPos, operation.size());
		doOperation(operation);
		str.insert(opPos, operation);

	}

	// finds the position of operator with the highest priority
	size_t findOperator(std::string_view str)
	{
		size_t opPos{};

		opPos = str.find_first_of('^');
		if (opPos != str.npos)
			return opPos;

		opPos = str.find_first_of("*/:");
		if (opPos != str.npos)
			return opPos;

		opPos = str.find_first_of("+-");
		if (opPos != str.npos && str.at(opPos) == '+')
			return opPos;

		if (opPos != str.npos)
		{
			if (opPos == 0)
				++opPos;
			while (!isANumber(str.at(opPos - 1)))
			{
				++opPos;
			}
			while (opPos != str.size() && isANumber(str.at(opPos)))
			{
				++opPos;
			}
			if (opPos != str.size())
				return opPos;
		}
		return str.npos;
	}

	// takes expression without parentheses, solves it and overwrites string with the answer
	void solveExpression(std::string& str)
	{
		size_t pos{ findOperator(str) };
		while (pos != str.npos)
		{
			doOperationAtPos(str, pos);
			pos = findOperator(str);
		}
	}

	// erases first '(' and last ')'
	// does nothing if string doesn't contain '(' as the first character
	void eraseBoundaryParentheses(std::string& str)
	{
		if (str.front() != '(')
			return;
		str.erase(str.find_first_of('('), 1);
		str.erase(str.find_last_of(')'), 1);
	}

	// Magnum Opus.
	// solves the expression in the passed string and overwrites string with the result
	void solveExpressionWithParentheses(std::string& str)
	{
		while (true) // that's probably not a good condition. Too bad!
		{
			size_t startParentheses{};
			size_t endParentheses{};
			size_t i{};
			while (i != str.size())
			{
				if (str.at(i) == '(')
					startParentheses = i;
				if (str.at(i) == ')')
				{
					endParentheses = i;
					break;
				}
				++i;
			}
			if (i == str.size())
				break;
			std::string expression{ str.substr(startParentheses, endParentheses - startParentheses + 1) };

			eraseBoundaryParentheses(expression);
			solveExpression(expression);

			str.replace(startParentheses, endParentheses - startParentheses + 1, expression);
		}
		solveExpression(str);
	}

	// ------------PREPROCESSING------------ //

	// WIP (not)
	// square root may be too difficult to program in at this point
	// or i'm just stupid
	// whatever, we've got POWER!
	// the parentheses must be good at the point of calling the function
	void solveSquareRoot(std::string& str)
	{
		// sqrt(4+(23-2)) sqrt23
		// oh god there's so many problems with this
		// it's supposed to solve before solving the main expression
		// i don't think that'll work very well
		constexpr std::string_view operation{ "sqrt" };
		size_t start{ str.find(operation) };

		if (start == str.npos)
			return;

		start += operation.size() - 1;
		size_t end{ start };

		if (str.at(start) != '(')
		{
			while (end != str.size() - 1 && isANumber(str.at(end)))
			{
				++end;
			}
		}
		if (str.at(start) == '(')
		{
			++end;
			for (int i{ 1 }; i != 0; ++end)
				// the parentheses must be good at this point
			{
				if (str.at(end) == '(')
					++i;
				if (str.at(end) == ')')
					--i;
			}
		}
		std::string expression{ str.substr(start, end - start) };
		solveExpressionWithParentheses(expression);

		double a{ std::stod(expression) };
		a = sqrt(a);
		expression = std::to_string(a);

		str.replace(start - 4, end - start, expression);
	}

	// replaces "pi" substring with g_pi and adds stars around it if needed
	// constructed for reuse (kind of)
	void insertPi(std::string& str)
	{
		constexpr std::string_view pi{ "pi" };
		size_t start{ str.find(pi) };
		while (start != str.npos)
		{
			if (start != 0 && isANumberOrParentheses(str.at(start - 1)) && str.at(start - 1) != '(')
				str.insert(start++, 1, '*');
			if (start + 1 != str.size() - 1 && isANumberOrParentheses(str.at(start + pi.size())) 
				&& str.at(start + pi.size()) != ')')     // my eyes hurt
				str.insert(start + pi.size(), 1, '*');
			str.replace(start, pi.size(), g_pi);
			start = str.find(pi);
		}
	}

	// ------------ERROR HANDLING------------ //

	// erases all spaces from a string if any exist
	void eraseSpaces(std::string& str)
	{
		size_t pos{ str.find_first_of(' ') };
		while (pos != str.npos)
		{
			str.erase(pos, 1);
			pos = str.find_first_of(' ');
		}
	}
	
	// puts a '*' near every parentheses without an operator
	void putStarNearParentheses(std::string& str)
	{
		for (auto i{ str.begin() }; i != str.end(); ++i)
		{
			if (i != str.begin() && *i == '(' && isANumberOrParentheses(*(i - 1)) && *(i - 1) != '(')
			{
				str.insert(i, '*');
			}
			if (i != str.end() - 1 && *i == ')' && isANumberOrParentheses(*(i + 1)) && *(i + 1) != ')')
			{
				str.insert(i + 1, '*');
			}
		}
	}

	// does exactly what is says
	void eraseEmptyParentheses(std::string& str)
	{
		size_t pos{ str.find("()") };
		while (pos != str.npos)
		{
			str.erase(pos, 2);
			pos = str.find("()");
		}
	}

	// makes all characters in the string lowercase
	void makeLowercase(std::string& str)
	{
		for (auto i{ str.begin() }; i != str.end(); ++i)
		{
			*i = static_cast<char>(std::tolower(*i)); // cast so compiler doesn't issue a warning about 
			                                          // int to char narrowing conversion
		}
	}

	// transforms string into a processable one (hopefully)
	void reformString(std::string& str)
	{
		eraseSpaces(str);
		eraseEmptyParentheses(str);
		putStarNearParentheses(str);
		makeLowercase(str);
	}


	// returns true if parentheses make sense and false otherwise
	bool areParenthesesGood(std::string_view str)
	{
		int count{ 0 }; // this can technically overflow, but it would be funny to see someone actually do it
		                // like, you need to type in at least 2,147,483,647 opening parentheses
		                // and it wouldn't even crash in the end
		for (auto i{ str.begin() }; i != str.end(); ++i)
		{
			if (count < 0)
				return false;
			if (*i == '(')
				++count;
			if (*i == ')')
				--count;
		}
		if (count == 0)
			return true;
		return false;
	}

	// returns true if every operator makes sense and false otherwise
	bool areOperatorsGood(std::string_view str)
	{
		for (auto i{ str.begin() }; i != str.end(); ++i)
		{
			if (!isANumberOrParentheses(*i))
			{
				if (*i != '-' && ((i == str.begin() || !isANumberOrParentheses(*(i - 1))) || *(i - 1) == '('))
					return false;
				if (i != str.end() - 1 && *(i + 1) != '-' && !isANumberOrParentheses(*(i + 1)))
					return false;
				if (i == str.end() - 1 || *(i + 1) == ')')
					return false;
			}
		}
		return true;
	}

	// returns true if string contains miscellaneous characters and false otherwise
	bool containsMiscChars(std::string_view str)
	{
		for (auto i{ str.begin() }; i != str.end(); ++i)
		{
			if (!isCharAcceptable(*i))
				return true;
		}
		return false;
	}

	// returns true if expression makes sense and false otherwise
	bool isStringGood(std::string_view str)
	{
		return areParenthesesGood(str) && areOperatorsGood(str) && !containsMiscChars(str);
	}

	// returns true if user wrote "exit" substring
	bool checkUserExit(std::string_view str)
	{
		size_t i{ str.find("exit") };
		if (i == str.npos)
			return false;
		return true;
	}
}