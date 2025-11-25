#include "intern.h"
#include "json.hpp"
#include <cpr/cpr.h>
#include <fstream>
#include <iostream>
#include <stdlib.h>
#include <vector>

using json = nlohmann::json;
//
// struct Data {
//   std::string title;
//   std::string body;
//   std::string userName;
//   std::string URL;
// };
//
// // overload >> operator for easier pritning
// std::ostream &operator<<(std::ostream &os, const Data &obj) {
//   os << "TITLE: " << obj.title << "\n"
//      << "username: " << obj.userName<< "\n"
//      << "BODY: " << obj.body << "\n"
//      << "URL: " << obj.URL;
//   return os;
// }
//

std::string getStringOrDefault(const json &j, const std::string &key,
                               const std::string &default_val) {
  if (!j.contains(key) || j[key].is_null()) {
    return default_val;
  }
  if (j[key].is_string()) {
    return j[key]
        .get_ref<const std::string &>(); // returns a refrence to the string
  }

  if (j[key].is_number() || j[key].is_boolean()) {
    return j[key].dump();
  }

  if (j[key].is_object() || j[key].is_boolean()) {
    return j[key].dump();
  }

  return default_val;
}

std::string formatIssue(const json &j) {
  std::cout << j;
  std::string issue;
  issue += "\nUrl of the issue: " + getStringOrDefault(j, "html_url", "");
  issue += "\nPoster of the issue: " +
           (j.contains("user") && !j["user"].is_null()
                ? getStringOrDefault(j["user"], "login", "Unknown")
                : "Unknown");

  issue += "\nTitle: " + getStringOrDefault(j, "title", "No title");
  issue +=
      "\nBody: " +
      getStringOrDefault(j, "body",
                         "No description provided"); // THIS FIXES THE NULL BOD

  if (j["comments"] > 0) { // save requests
    json comments = getComments(
        j["comments_url"]); // yes you can append /comments at the end // of the
                            // issue url, but this is safer and there isn't much
                            // of a performance  hit

    if (comments.is_array()) {
      for (const json &comment : comments) {
        issue += "\n commenter:" +
                 (comment.contains("user") && !comment["user"].is_null()
                      ? getStringOrDefault(comment["user"], "login", "Unknown")
                      : "Unknown");
        issue += "\ncomment:" +
                 getStringOrDefault(comment, "body", "didn't find the comment");

        issue += "=====";
      }
    }
  }
  return issue;
}

void loadEnvFile(const std::string &filename = ".env") {
  std::ifstream file(filename);
  std::string line;

  while (std::getline(file, line)) {
    if (line.empty() || line[0] == '#')
      continue;

    auto delimiterPos = line.find('=');
    if (delimiterPos != std::string::npos) {
      std::string key = line.substr(0, delimiterPos);
      std::string value = line.substr(delimiterPos + 1);

      if (!value.empty() && value.front() == '"' && value.back() == '"') {
        value = value.substr(1, value.length() - 2);
      }

      setenv(key.c_str(), value.c_str(), 1);
    }
  }
}

int writeToFile(std::string filename, std::string content) {

  std::ofstream file(filename);
  if (file.is_open()) {
    file << content;
    file.close();
  } else {
    std::cerr << "Unable to open file: " << filename << std::endl;
    return 1;
  }

  return 0;
}

int main() {
  loadEnvFile();
  string gemeniApiKey = std::getenv("GEMENI_APIKEY");
  string githubApiKey = std::getenv("GITHUB_APIKEY");
  std::vector<std::string> repos = readConfig();
  setupSession(githubApiKey);
  string reposData;
  for (string repo : repos) {
    reposData += "\n--------------------------------------\n";
    reposData += "Project: \n" + repo;
    json issues = getIssues(repo);
    if (issues.empty()) {
      std::cout << "No issues found or error occurred" << std::endl;
      continue;
    } else if (!issues.empty() && issues.is_array()) {
      for (const auto &issue : issues) {
        reposData += formatIssue(issue);
        reposData += "\n==================\n";
        std::cout << reposData;
      }
    } else {
      reposData += formatIssue(issues);
    }
    reposData += "\n README:\n" + getReadme(repo);
  }

  std::string generated = readSystemPrompt() + reposData;
  std::string airesp = gemeniGenerateText(

      gemeniApiKey, generated, "gemini-2.5-flash");
  string outputFile = "output.md";
	writeToFile("generated.txt",generated);
  writeToFile(outputFile, airesp);
  return 0;
}

