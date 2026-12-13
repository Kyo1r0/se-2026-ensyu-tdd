#include <cstdlib>
#include <iostream>
#include <fstream>
#include <string>

using namespace std;


string BuildSubmit(string name) {
    string src = "./submit-" + name + ".cpp";
    string exe = "./submit-" + name;

    string make = "sh make-submit.sh " + name;
    if (system(make.c_str()) != 0) return "";

    string compile = "g++ " + src + " -o " + exe;
    if (system(compile.c_str()) != 0) return "";

    return exe;
}


void Exec(string& exe, istream& in,ostream& out) {
    {
        ofstream f("input.txt");
        f << in.rdbuf();
    }
    
    string cmd = exe + " < input.txt > output.txt";
    system(cmd.c_str());

    ifstream f("output.txt");
    out << f.rdbuf(); 
}