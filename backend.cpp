#include <string>
#include <vector>
#include <ctime>
#include "Account.h"

using namespace std;

vector<Account> accounts;

int findAccount(const string& name)
{
    for (int i = 0; i < (int)accounts.size(); i++)
    {
        if (accounts[i].username == name)
            return i;
    }
    return -1;
}