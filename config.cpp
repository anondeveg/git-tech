#include "intern.h"
#include <fstream>
#include <iostream>
#include <vector>

// CONFIGURE

// number of issues to go back to when using the api;
std::string LIMIT_ISSUES = "40";

using namespace std;

std::vector<std::string> readConfig() {
  string temp{};
  vector<string> repos{};
  ifstream reposFile("repos.txt");

  while (getline(reposFile, temp)) {
    repos.push_back(temp);
  };

  return repos;
}

std::string readSystemPrompt(){
  ifstream promptFile("SystemPrompt.txt");
  std::stringstream buffer;
	buffer << promptFile.rdbuf();
  string prompt = buffer.str();


					
  return prompt;
}
