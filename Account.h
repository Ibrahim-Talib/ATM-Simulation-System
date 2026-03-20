#pragma once
#include <string>
#include <vector>
#include <ctime>
using namespace std;

struct Account {
    string username;
    string password;
    double balance = 0.0;
    vector<string> transactions;
    int failedAttempts = 0;
    time_t lockTime = 0;
};

extern vector<Account> accounts;   
int findAccount(const string &name);