#include "crow_all.h"
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

// ================== FAKE NEWS DETECTION LOGIC ==================
string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

// Simple heuristic model - You can replace with ONNX model later
string predictModel(string text) {
    string low = toLower(text);
    
    vector<string> fakePatterns = {
        "shocking", "you wont believe", "viral", "breaking", "secret revealed",
        "miracle", "100% true", "click here", "doctors hate", "exposed",
        "conspiracy", "whatsapp forward", "share immediately"
    };

    int fakeScore = 0;
    for (auto pattern : fakePatterns) {
        if (low.find(pattern) != string::npos) {
            fakeScore++;
        }
    }

    // Rule 1: Too many capital letters = fake
    int caps = 0;
    for (char c : text) if (isupper(c)) caps++;
    if (caps > text.length() * 0.4) fakeScore++;

    // Rule 2: Too short sensational text = fake
    if (text.length() < 70) fakeScore++;

    if (fakeScore >= 2) return "FAKE";
    else return "REAL";
}

// ================== SERVER ==================
int main() {
    crow::SimpleApp app;

    // Enable CORS for frontend
    CROW_ROUTE(app, "/").methods(crow::HTTPMethod::GET, crow::HTTPMethod::OPTIONS)
    ([](const crow::request& req, crow::response& res){
        res.set_header("Access-Control-Allow-Origin", "*");
        res.write