#ifndef INTERN_H  // stands for internals
#define INTERN_H
#include <vector>
#include <string>
#include "json.hpp"
#include <iostream>
using json = nlohmann::json;
using string = std::string;
extern std::string LIMIT_ISSUES;
// coonfig
std::vector<std::string> readConfig();


template <typename T>
void printVector(const std::vector<T> &vec) {
  for (T item : vec) {
					std::cout << item << "\n";
  }
}

std::string readSystemPrompt();

// API
void setupSession(std::string APITOKEN);
 
json getIssues(const std::string& URL); 

std::string getReadme(const std::string &URL);

json getComments(const std::string &commentsURL);
// ai

string gemeniGenerateText(string apiKey, string prompt, string model);
#endif //  INTERN_H
