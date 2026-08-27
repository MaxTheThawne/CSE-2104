/*
Write a program to support multi-digit numbers in the conversion of an infix
expression to postfix notation and the evaluation of the resulting postfix
expression. For example, your code should convert this infix expression to its
appropriate postfix notation: (12 + 34) * 56 - 78 / 9. Then evaluate the result of this
expression from the postfix notation.
*/

#include <bits/stdc++.h>
using namespace std;

stack<char> S;
stack<double> N;

int priority(char s) {
    if (s == '^')
        return 100;
    else if (s == '*' || s == '/')
        return 50;
    else if (s == '+' || s == '-')
        return 20;
    else
        return 0;
}

bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

string infixToPostfix(string infix) {
    string postfix = "";
    int i = 0;
    int n = infix.size();

    while (i < n) {
        char symbol = infix[i];

        if (symbol == ' ') {
            i++;
            continue;
        }

        if (symbol >= '0' && symbol <= '9') {
            string num = "";
            while (i < n && infix[i] >= '0' && infix[i] <= '9') {
                num = num + infix[i];
                i++;
            }
            postfix = postfix + num + " ";
            continue;
        }

        else if (symbol == '(') {
            S.push(symbol);
            i++;
        }

        else if (symbol == ')') {
            while (!S.empty() && S.top() != '(') {
                postfix = postfix + S.top();
                postfix = postfix + " ";
                S.pop();
            }
            if (!S.empty()) {
                S.pop();
            }
            i++;
        }

        else {
            while (!S.empty() && priority(S.top()) >= priority(symbol)) {
                postfix = postfix + S.top();
                postfix = postfix + " ";
                S.pop();
            }
            S.push(symbol);
            i++;
        }
    }

    while (!S.empty()) {
        postfix = postfix + S.top();
        postfix = postfix + " ";
        S.pop();
    }

    return postfix;
}

double evaluatePostfix(string postfix) {
    int i = 0;
    int n = postfix.size();

    while (i < n) {
        char c = postfix[i];

        if (c == ' ') {
            i++;
            continue;
        }

        if (c >= '0' && c <= '9') {
            double num = 0;
            while (i < n && postfix[i] >= '0' && postfix[i] <= '9') {
                num = num * 10 + (postfix[i] - '0');
                i++;
            }
            N.push(num);
            continue;
        }

        if (isOperator(c)) {
            double val2 = N.top();
            N.pop();
            double val1 = N.top();
            N.pop();
            double result = 0;

            if (c == '+')
                result = val1 + val2;
            else if (c == '-')
                result = val1 - val2;
            else if (c == '*')
                result = val1 * val2;
            else if (c == '/')
                result = val1 / val2;
            else if (c == '^')
                result = pow(val1, val2);

            N.push(result);
            i++;
        }
    }

    return N.top();
}

int main() {
    string infix;
    getline(cin, infix);

    string postfix = infixToPostfix(infix);
    cout << "Infix expression: " << infix << endl;
    cout << "Postfix expression: " << postfix << endl;

    double result = evaluatePostfix(postfix);
    cout << "Result of evaluation: " << result << endl;

    return 0;
}
/*
Output
Infix expression: (12 + 34) * 56 - 78 / 9
Postfix expression: 12 34 + 56 * 78 9 / - 
Result of evaluation: 2567.33
*/