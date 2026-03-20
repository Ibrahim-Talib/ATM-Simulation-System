#include <iostream>
#include <SFML/Graphics.hpp>
#include <string>
#include <sstream>
#include <iomanip>
#include "Account.h"

using namespace std;

// screen number

int screen = 0;

// Colour presets for panels

sf::Color C_BG          ( 15,  20,  30);   // dark navy background
sf::Color C_PANEL       ( 25,  33,  50);   // slightly lighter panel
sf::Color C_GREEN       (  0, 200, 120);   // accent green
sf::Color C_GREEN_DARK  (  0, 140,  85);   // darker green (hover)
sf::Color C_WHITE       (220, 230, 240);   // main text
sf::Color C_GRAY        (120, 140, 165);   // dim text / labels
sf::Color C_INPUT       ( 35,  45,  65);   // text box background
sf::Color C_INPUT_ON    ( 45,  58,  85);   // text box when selected
sf::Color C_RED         (180,  60,  60);
sf::Color C_RED_DARK    (140,  40,  40);
sf::Color C_YELLOW      (220, 150,  30);
sf::Color C_YELLOW_DARK (170, 110,  20);
sf::Color C_BLUE_GRAY   ( 55,  70, 100);
sf::Color C_BLUE_DARK   ( 40,  52,  80);

// Box

void drawBox(sf::RenderWindow& win, float x, float y,
             float w, float h, sf::Color color)
{
    sf::RectangleShape box({w, h});
    box.setPosition({x, y});
    box.setFillColor(color);
    win.draw(box);
}

void drawBoxOutline(sf::RenderWindow& win, float x, float y,
                    float w, float h, sf::Color fill, sf::Color border)
{
    sf::RectangleShape box({w, h});
    box.setPosition({x, y});
    box.setFillColor(fill);
    box.setOutlineThickness(2.f);
    box.setOutlineColor(border);
    win.draw(box);
}

void drawText(sf::RenderWindow& win, const sf::Font& font,
              const string& str, unsigned int size,
              float x, float y, sf::Color color = sf::Color(220,230,240))
{
    sf::Text t(font, str, size);
    t.setFillColor(color);
    t.setPosition({x, y});
    win.draw(t);
}

void drawTextCentre(sf::RenderWindow& win, const sf::Font& font,
                    const string& str, unsigned int size,
                    float y, sf::Color color = sf::Color(220,230,240))
{
    sf::Text t(font, str, size);
    t.setFillColor(color);
    float x = (480.f - t.getLocalBounds().size.x) / 2.f;
    t.setPosition({x, y});
    win.draw(t);
}

void drawButton(sf::RenderWindow& win, const sf::Font& font,
                float x, float y, float w, float h,
                const string& label, sf::Color color)
{
    drawBox(win, x, y, w, h, color);
    sf::Text t(font, label, 16);
    t.setFillColor(sf::Color(10, 15, 25));
    t.setStyle(sf::Text::Style::Bold);
    float lx = x + (w - t.getLocalBounds().size.x) / 2.f;
    float ly = y + (h - t.getLocalBounds().size.y) / 2.f - 3.f;
    t.setPosition({lx, ly});
    win.draw(t);
}

void drawInputBox(sf::RenderWindow& win, const sf::Font& font,
                  float x, float y, float w, float h,
                  const string& label, const string& typedText,
                  bool isPassword, bool isSelected)
{
    sf::Color boxColor  = isSelected ? C_INPUT_ON : C_INPUT;
    sf::Color lineColor = isSelected ? C_GREEN    : sf::Color(55, 70, 100);
    drawBoxOutline(win, x, y, w, h, boxColor, lineColor);
    drawText(win, font, label, 13, x, y - 20.f, C_GRAY);
    string shown = isPassword ? string(typedText.size(), '*') : typedText;
    if (isSelected) shown += "|";
    drawText(win, font, shown, 16, x + 12.f, y + h / 2.f - 10.f);
}

bool mouseInBox(float mx, float my,
                float bx, float by, float bw, float bh)
{
    return mx >= bx && mx <= bx + bw &&
           my >= by && my <= by + bh;
}

string toMoney(double amount)
{
    ostringstream ss;
    ss << fixed << setprecision(2) << amount;
    return "$" + ss.str();
}

// Main 

int main()
{
    sf::RenderWindow window(sf::VideoMode({480u, 640u}), "ATM Simulator",
                            sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.openFromFile("consola.ttf"))
{
    std::cout << "ERROR: Could not load consola.ttf\n";
    std::cout << "Make sure consola.ttf is in the same folder as atm.exe\n";
    system("pause");
    return -1;
}

    // Login screen state

    string loginUser = "";
    string loginPass = "";
    int    loginBox  = 0;   

    // Sign-up screen state

    string signupUser = "";
    string signupPass = "";
    int    signupBox  = 0;

    // Account screen state

    string amountText     = "";
    bool   amountSelected = false;
    bool   showHistory    = false;

    // Message popup state

    string messageText  = "";
    int    returnScreen = 0;

    // Who is logged in (-1 = nobody)

    int loggedInIndex = -1;

    // Mouse position (updated every frame)

    float mx = 0, my = 0;

    // ── Main loop ────────────────────────────────────────────
    while (window.isOpen())
    {
        sf::Vector2i mpos = sf::Mouse::getPosition(window);
        mx = (float)mpos.x;
        my = (float)mpos.y;

        // ── EVENTS ───────────────────────────────────────────
        while (auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (auto* te = event->getIf<sf::Event::TextEntered>())
            {
                uint32_t c = te->unicode;
                string* target = nullptr;

                if      (screen == 1 && loginBox  == 1) target = &loginUser;
                else if (screen == 1 && loginBox  == 2) target = &loginPass;
                else if (screen == 2 && signupBox == 1) target = &signupUser;
                else if (screen == 2 && signupBox == 2) target = &signupPass;
                else if (screen == 3 && amountSelected) target = &amountText;

                if (target)
                {
                    if (c == 8 && !target->empty())
                        target->pop_back();
                    else if (c >= 32 && c < 127 && target->size() < 32)
                        *target += (char)c;
                }
            }

            // Mouse click
            if (auto* mb = event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mb->button == sf::Mouse::Button::Left)
                {
                    float cx = (float)mb->position.x;
                    float cy = (float)mb->position.y;

                    // ─── MAIN MENU ────────────────────────────
                    if (screen == 0)
                    {
                        if (mouseInBox(cx,cy, 140,300,200,48))
                        {
                            screen = 1;
                            loginUser = ""; loginPass = ""; loginBox = 0;
                        }
                        if (mouseInBox(cx,cy, 140,365,200,48))
                        {
                            screen = 2;
                            signupUser = ""; signupPass = ""; signupBox = 0;
                        }
                        if (mouseInBox(cx,cy, 140,430,200,48))
                            window.close();
                    }

                    // ─── LOGIN ────────────────────────────────
                    else if (screen == 1)
                    {
                        if      (mouseInBox(cx,cy, 100,240,280,42)) loginBox = 1;
                        else if (mouseInBox(cx,cy, 100,330,280,42)) loginBox = 2;
                        else    loginBox = 0;

                        if (mouseInBox(cx,cy, 100,410,280,46))   // LOG IN button
                        {
                            int idx = findAccount(loginUser);
                            if (idx == -1)
                            {
                                messageText = "Account not found!";
                                returnScreen = 1; screen = 4;
                            }
                            else
                            {
                                Account& acc = accounts[idx];

                                if (acc.lockTime != 0)
                                {
                                    double waited = difftime(time(0), acc.lockTime);
                                    if (waited < 60)
                                    {
                                        int left = (int)(60 - waited);
                                        messageText = "Account locked!\nWait " + to_string(left) + "s.";
                                        returnScreen = 1; screen = 4;
                                    }
                                    else { acc.lockTime = 0; acc.failedAttempts = 0; }
                                }

                                if (screen == 1)
                                {
                                    if (acc.password == loginPass)
                                    {
                                        acc.failedAttempts = 0;
                                        loggedInIndex  = idx;
                                        amountText     = "";
                                        amountSelected = false;
                                        showHistory    = false;
                                        screen = 3;
                                    }
                                    else
                                    {
                                        acc.failedAttempts++;
                                        loginPass = "";
                                        if (acc.failedAttempts >= 3)
                                        {
                                            acc.lockTime = time(0);
                                            acc.failedAttempts = 0;
                                            messageText = "Too many attempts!\nLocked 60 seconds.";
                                        }
                                        else
                                            messageText = "Wrong password! Attempt "
                                                + to_string(acc.failedAttempts) + " of 3.";
                                        returnScreen = 1; screen = 4;
                                    }
                                }
                            }
                        }

                        if (mouseInBox(cx,cy, 100,470,280,40)) screen = 0;   // BACK
                    }

                    // ─── SIGN UP ──────────────────────────────
                    else if (screen == 2)
                    {
                        if      (mouseInBox(cx,cy, 100,240,280,42)) signupBox = 1;
                        else if (mouseInBox(cx,cy, 100,330,280,42)) signupBox = 2;
                        else    signupBox = 0;

                        if (mouseInBox(cx,cy, 100,410,280,46))   // CREATE button
                        {
                            if (signupUser.empty() || signupPass.empty())
                                messageText = "Fields cannot be empty!";
                            else if (findAccount(signupUser) != -1)
                                messageText = "Username already taken!";
                            else
                            {
                                accounts.push_back({signupUser, signupPass});
                                messageText = "Account created!\nYou can now log in.";
                                returnScreen = 0; screen = 4;
                            }
                            if (screen == 2) { returnScreen = 2; screen = 4; }
                        }

                        if (mouseInBox(cx,cy, 100,470,280,40)) screen = 0;   // BACK
                    }

                    // ─── ACCOUNT ──────────────────────────────
                    else if (screen == 3)
                    {
                        Account& acc = accounts[loggedInIndex];

                        if (showHistory)
                        {
                            showHistory = false; 
                        }
                        else
                        {
                            amountSelected = mouseInBox(cx,cy, 100,250,280,42);

                            // DEPOSIT
                            if (mouseInBox(cx,cy, 100,310,130,42))
                            {
                                try {
                                    double amt = stod(amountText);
                                    if (amt <= 0) throw invalid_argument("");
                                    acc.balance += amt;
                                    acc.transactions.push_back("Deposited " + toMoney(amt));
                                    if (acc.transactions.size() > 5)
                                        acc.transactions.erase(acc.transactions.begin());
                                    messageText = "Deposited " + toMoney(amt) + "!";
                                    amountText  = "";
                                } catch (...) { messageText = "Enter a valid amount!"; }
                                returnScreen = 3; screen = 4;
                            }

                            // WITHDRAW
                            if (mouseInBox(cx,cy, 250,310,130,42))
                            {
                                try {
                                    double amt = stod(amountText);
                                    if (amt <= 0)          { messageText = "Enter a valid amount!";    throw runtime_error(""); }
                                    if (amt > acc.balance) { messageText = "Insufficient balance!";    throw runtime_error(""); }
                                    if (amt > 20000)       { messageText = "Max withdrawal is $20,000!"; throw runtime_error(""); }
                                    acc.balance -= amt;
                                    acc.transactions.push_back("Withdrew " + toMoney(amt));
                                    if (acc.transactions.size() > 5)
                                        acc.transactions.erase(acc.transactions.begin());
                                    messageText = "Withdrew " + toMoney(amt) + "!";
                                    amountText  = "";
                                } catch (...) {}
                                returnScreen = 3; screen = 4;
                            }

                            // HISTORY
                            if (mouseInBox(cx,cy, 100,365,130,38)) showHistory = true;

                            // DELETE
                            if (mouseInBox(cx,cy, 250,365,130,38))
                            {
                                int idx = findAccount(acc.username);
                                if (idx != -1) accounts.erase(accounts.begin() + idx);
                                loggedInIndex = -1;
                                messageText   = "Account deleted.";
                                returnScreen  = 0; screen = 4;
                            }

                            // LOG OUT
                            if (mouseInBox(cx,cy, 155,415,170,36))
                            { loggedInIndex = -1; screen = 0; }
                        }
                    }

                    // ─── MESSAGE POPUP — click anywhere to close
                    else if (screen == 4)
                        screen = returnScreen;
                }
            }
        }

        // ── BUTTON COLOURS (hover effect every frame) ─────────────────────
        sf::Color colLogin    = mouseInBox(mx,my,140,300,200,48) ? C_GREEN_DARK  : C_GREEN;
        sf::Color colSignup   = mouseInBox(mx,my,140,365,200,48) ? C_GREEN_DARK  : C_GREEN;
        sf::Color colExit     = mouseInBox(mx,my,140,430,200,48) ? C_RED_DARK    : C_RED;
        sf::Color colDoLogin  = mouseInBox(mx,my,100,410,280,46) ? C_GREEN_DARK  : C_GREEN;
        sf::Color colBack1    = mouseInBox(mx,my,100,470,280,40) ? C_BLUE_DARK   : C_BLUE_GRAY;
        sf::Color colDoSignup = mouseInBox(mx,my,100,410,280,46) ? C_GREEN_DARK  : C_GREEN;
        sf::Color colBack2    = mouseInBox(mx,my,100,470,280,40) ? C_BLUE_DARK   : C_BLUE_GRAY;
        sf::Color colDeposit  = mouseInBox(mx,my,100,310,130,42) ? C_GREEN_DARK  : C_GREEN;
        sf::Color colWithdraw = mouseInBox(mx,my,250,310,130,42) ? C_YELLOW_DARK : C_YELLOW;
        sf::Color colHistory  = mouseInBox(mx,my,100,365,130,38) ? C_BLUE_DARK   : C_BLUE_GRAY;
        sf::Color colDelete   = mouseInBox(mx,my,250,365,130,38) ? C_RED_DARK    : C_RED;
        sf::Color colLogout   = mouseInBox(mx,my,155,415,170,36) ? C_BLUE_DARK   : C_BLUE_GRAY;

        // ── DRAW ─────────────────────────────────────────────
        window.clear(C_BG);

        // Header on every screen
        drawBox(window, 0, 0, 480, 80, C_PANEL);
        drawTextCentre(window, font, "ATM SIMULATOR",        22, 16, C_GREEN);
        drawTextCentre(window, font, "SECURE BANKING TERMINAL", 11, 46, C_GRAY);
        drawBox(window, 0, 80, 480, 2, C_GREEN);   // green line

        // ── MAIN MENU ────────────────────────────────────────
        if (screen == 0)
        {
            drawTextCentre(window, font, "WELCOME",                 28, 160);
            drawTextCentre(window, font, "Please select an option", 14, 205, C_GRAY);
            drawButton(window, font, 140, 300, 200, 48, "LOG IN",  colLogin);
            drawButton(window, font, 140, 365, 200, 48, "SIGN UP", colSignup);
            drawButton(window, font, 140, 430, 200, 48, "EXIT",    colExit);
        }

        // ── LOGIN ─────────────────────────────────────────────
        else if (screen == 1)
        {
            drawTextCentre(window, font, "LOG IN", 24, 150);
            drawInputBox(window, font, 100,240,280,42, "USERNAME", loginUser, false, loginBox==1);
            drawInputBox(window, font, 100,330,280,42, "PASSWORD", loginPass, true,  loginBox==2);
            drawButton(window, font, 100, 410, 280, 46, "LOG IN", colDoLogin);
            drawButton(window, font, 100, 470, 280, 40, "BACK",   colBack1);
        }

        // ── SIGN UP ───────────────────────────────────────────
        else if (screen == 2)
        {
            drawTextCentre(window, font, "CREATE ACCOUNT", 22, 150);
            drawInputBox(window, font, 100,240,280,42, "NEW USERNAME", signupUser, false, signupBox==1);
            drawInputBox(window, font, 100,330,280,42, "PASSWORD",     signupPass, true,  signupBox==2);
            drawButton(window, font, 100, 410, 280, 46, "CREATE ACCOUNT", colDoSignup);
            drawButton(window, font, 100, 470, 280, 40, "BACK",           colBack2);
        }

        // ── ACCOUNT ───────────────────────────────────────────
        else if (screen == 3 && loggedInIndex != -1)
        {
            Account& acc = accounts[loggedInIndex];

            // Balance card
            drawBox(window, 60, 100, 360, 100, C_PANEL);
            drawText(window, font, acc.username, 13, 80, 113, C_GRAY);
            drawTextCentre(window, font, "Current Balance",    12, 113, C_GRAY);
            drawTextCentre(window, font, toMoney(acc.balance), 32, 138, C_GREEN);

            drawBox(window, 60, 215, 360, 1, sf::Color(45,58,85));
            drawTextCentre(window, font, "ENTER AMOUNT", 12, 228, C_GRAY);

            drawInputBox(window, font, 100,250,280,42, "Amount ($)", amountText, false, amountSelected);

            drawButton(window, font, 100, 310, 130, 42, "DEPOSIT",  colDeposit);
            drawButton(window, font, 250, 310, 130, 42, "WITHDRAW", colWithdraw);
            drawButton(window, font, 100, 365, 130, 38, "HISTORY",  colHistory);
            drawButton(window, font, 250, 365, 130, 38, "DELETE",   colDelete);
            drawButton(window, font, 155, 415, 170, 36, "LOG OUT",  colLogout);

            // History overlay
            if (showHistory)
            {
                drawBoxOutline(window, 40, 100, 400, 380, sf::Color(20,27,42), C_GREEN);
                drawTextCentre(window, font, "LAST 5 TRANSACTIONS", 15, 115, C_GREEN);
                drawBox(window, 60, 144, 360, 1, C_GREEN_DARK);

                if (acc.transactions.empty())
                    drawTextCentre(window, font, "No transactions yet.", 14, 250, C_GRAY);
                else
                    for (int i = 0; i < (int)acc.transactions.size(); i++)
                    {
                        bool isDeposit = acc.transactions[i].find("Deposited") != string::npos;
                        sf::Color txColor = isDeposit ? C_GREEN : sf::Color(220,100,100);
                        drawText(window, font, acc.transactions[i], 14, 80, 160 + i*40.f, txColor);
                        drawBox(window, 80, 196 + i*40.f, 320, 1, sf::Color(45,58,85));
                    }

                drawTextCentre(window, font, "Click anywhere to close", 12, 455, C_GRAY);
            }
        }

        // ── MESSAGE POPUP ─────────────────────────────────────
        else if (screen == 4)
        {
            drawBoxOutline(window, 80, 220, 320, 180, sf::Color(20,27,42), C_GREEN);

            // Split message on \n and draw each line
            istringstream ss(messageText);
            string line;
            int row = 0;
            while (getline(ss, line))
            {
                drawTextCentre(window, font, line, 16, 270 + row * 30.f);
                row++;
            }
            drawTextCentre(window, font, "Click to continue", 12, 375, C_GRAY);
        }

        window.display();
    }

    return 0;
}