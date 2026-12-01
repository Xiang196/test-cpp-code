// @desc: a really simple double stack-based calculator
// @created: 2026-12-01
// @std: c++17
//
// Write what you want to verify here. Use TC_CHECK from include/tc.hpp
// if the snippet should report pass/fail; otherwise just print with
// std::cout and exit 0.

#include <exception>
#include <iostream>
#include <sstream>
#include <stack>
#include <stdexcept>
#include <string>

namespace {

int priorityOf(char thisChar) {
  if (thisChar == '+' || thisChar == '-') {
    return 1;
  }
  if (thisChar == '*' || thisChar == '/') {
    return 2;
  }
  return 0;
}

int calculate(int left, char opr, int right) {  // NOLINT(bugprone-easily-swappable-parameters)
  switch (opr) {
  case '+':
    return left + right;
  case '-':
    return left - right;
  case '*':
    return left * right;
  case '/':
    return left / right;
  default:
    throw std::invalid_argument("invalid operator");
  }
}

void operate(std::stack<int> &intStack, std::stack<char> &operatorStack) {
  int right = intStack.top();
  intStack.pop();
  int left = intStack.top();
  intStack.pop();
  char opr = operatorStack.top();
  operatorStack.pop();
  int result = calculate(left, opr, right);
  intStack.push(result);
}

}  // namespace

int main() {
  try {
    std::stack<int> intStack;
    std::stack<char> operatorStack;
    std::string expression;

    std::cout << "Enter expression: ";
    expression = "114514+265*4-8";
    // std::getline(std::cin >> std::ws, expression);

    std::istringstream iss(expression);
    int tempInt = 0;
    char tempOperator = '+';

    while (true) {
      if (iss >> tempInt) {
        std::cout << "[Debug] " << tempInt << "\n";
        intStack.push(tempInt);
      } else if (iss.bad()) {
        throw std::runtime_error("very bad");
      } else if (iss.eof()) {
        break;
      } else {
        throw std::invalid_argument("invalid input");
      }

      if (iss >> tempOperator) {
        std::cout << "[Debug] " << tempOperator << "\n";
        while (!operatorStack.empty() && priorityOf(tempOperator) <= priorityOf(operatorStack.top())) {
          operate(intStack, operatorStack);
        }
        operatorStack.push(tempOperator);
      } else if (iss.bad()) {
        throw std::runtime_error("very bad");
      } else if (iss.eof()) {
        break;
      } else {
        throw std::invalid_argument("invalid input");
      }
    }

    while (!operatorStack.empty()) {
      operate(intStack, operatorStack);
    }

    int result = intStack.top();
    std::cout << result << '\n';
  } catch (std::exception &er) {
    std::cerr << "[Error] " << er.what() << "\n";
  }
}
