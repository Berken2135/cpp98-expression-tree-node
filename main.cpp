// main.cpp
// Komut döngüsü: enter, vars, print, comp, join, quit

#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include "CTree.h"

using namespace std;

int main() {
    CTree tree;
    string cmd;

    cout << "Commands: enter <expr>, vars, print, comp <vals>, join <expr>, quit\n";

    while (true) {
        cout << "> ";
        if (!(cin >> cmd)) break;

        if (cmd == "quit" || cmd == "exit") {
            break;
        } else if (cmd == "enter") {
            string restOfLine;
            getline(cin, restOfLine);
            int start = restOfLine.find_first_not_of(" \t");
            if (start != string::npos)
                restOfLine = restOfLine.substr(start);
            else
                restOfLine = "";
            tree.fromString(restOfLine);
        } else if (cmd == "vars") {
            tree.printVars();
        } else if (cmd == "print") {
            tree.printPrefix();
        } else if (cmd == "comp") {
            string rest;
            getline(cin, rest);          // örn: " 1 2 3"
            stringstream ss(rest);

            vector<int> vals;
            int x;
            while (ss >> x) vals.push_back(x);

            double res = tree.evaluate(vals);
            cout << res << "\n";
        } else if (cmd == "join") {
            string rest;
            getline(cin, rest);          // örn: " + x y"
            int start = rest.find_first_not_of(" \t");
            if (start != string::npos)
                rest = rest.substr(start);
            else
                rest = "";

            CTree other;
            other.fromString(rest);

            tree = tree + other;         // join işlemi
        } else {
            cout << "Sorry bro:(\n";
            string dummy;
            getline(cin, dummy);
            cout << dummy << "\n";
        }
    }

    return 0;
}



// Test için:
// enter + a
// print
// vars
// enter + + a
//print
//vars
// enter + 3 4 5    , print , vars
// comp 10
// join + x 1       , print
//++i i++