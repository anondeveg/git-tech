#include "intern.h"
#include "json.hpp"
#include <cpr/cpr.h>
#include <iostream>

using json = nlohmann::json;
cpr::Session session;

void setupSession(std::string APITOKEN) {
  session.SetHeader(cpr::Header{{"Authorization", "Bearer" + APITOKEN},
                                {"Content-Type", "application/json"}});
}

json getIssues(const std::string &URL) {
  std::string URI = "https://api.github.com/repos/" + URL +
                    "/issues?state=all&per_page=" + LIMIT_ISSUES;
  session.SetUrl(cpr::Url{URI});
  cpr::Response r = session.Get();
  std::cout << r.status_line;
  if (r.status_code != 200) {
    std::cout << "NOT 200" << ": " + URI;
  }
  try {
    std::cout << r.text;
    json x = json::parse(r.text);
    return x;
  } catch (const std::runtime_error &e) {
    std::cerr << "Caught an error: " << e.what() << std::endl;
    return json{};
  } // JSON text stringb
}

json getComments(const std::string &commentsURL) {
  session.SetUrl(cpr::Url{(commentsURL)});
  cpr::Response r = session.Get();
  std::cout << r.status_line;

  if (r.status_code != 200) {
    std::cout << "NOT 200" << ": " + commentsURL;
  }

  return json::parse(r.text);
}

std::string getReadme(const std::string &URL) {
  std::string BaseURI =
      "https://raw.githubusercontent.com/" + URL +
      "/refs/heads/master/"; // make branch name dynamic based on the api
  std::string URI =
      BaseURI + "README"; // users on github either make it just README or
                          // README.md so we are trying both
  session.SetUrl(cpr::Url{(URI)});
  cpr::Response r = session.Get();
  if (r.status_code != 200 &&
      r.status_code == 404) { // file not found try the README.md
    URI = BaseURI + "README.md";
    r = cpr::Get(cpr::Url{(URI)});
    if (r.status_code != 200)

      return "Couldn't get README file";
  } else {

    return "Couldn't get README file";
  }
  return r.text;
}
