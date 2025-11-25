#include "json.hpp"
#include <cpr/cpr.h>
#include <iostream>
using json = nlohmann::json;

using namespace std;

string gemeniGenerateText(string apiKey, string prompt, string model) {
  string URI = "https://generativelanguage.googleapis.com/v1beta/models/" +
               model + ":generateContent";
  json requestBody = {
      {"contents",
       json::array(
           {{{"parts", json::array({
                           {{"text", prompt}} // prompt is automatically escaped
                       })}}})}};
  cpr::Response r = cpr::Post(
      cpr::Url{URI},
      cpr::Body{requestBody.dump()},
      cpr::Header{{"Content-Type", "application/json"},
                  {"x-goog-api-key", apiKey}});
	cout << r.text;
  return json::parse(r.text)["candidates"][0]["content"]["parts"][0]["text"]; }
