
#include <curl/curl.h>
#include <iostream>
#include <nlohmann/json.hpp>
#include <string>

using json = nlohmann::json;

size_t writeCallback(void *contents, size_t size, size_t nmemb,
                     std::string *response) {
  response->append((char *)contents, size * nmemb);
  return size * nmemb;
}

void makeRequest(const std::string &url, const std::string &method,
                 const json &body = json()) {
  CURL *curl = curl_easy_init();
  std::string response;
  long status = 0;

  struct curl_slist *headers = NULL;
  headers = curl_slist_append(headers, "Content-Type: application/json");

  std::string bodyStr;
  if (!body.is_null() && !body.empty()) {
    bodyStr = body.dump();
    headers = curl_slist_append(
        headers, ("Content-Length: " + std::to_string(bodyStr.size())).c_str());
  }

  curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
  curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

  if (method == "POST") {
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, bodyStr.c_str());
  } else if (method == "PUT" || method == "PATCH") {
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, method.c_str());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, bodyStr.c_str());
  } else if (method == "DELETE") {
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "DELETE");
  }

  CURLcode res = curl_easy_perform(curl);
  curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status);

  std::cout << "\n====== " << method << " ======\n";
  std::cout << "Status Code: " << status << "\n";
  std::cout << "Response:\n" << response << "\n";

  curl_easy_cleanup(curl);
  curl_slist_free_all(headers);
}

int main() {
  makeRequest("http://localhost:3500/tasks/", "GET");

  // makeRequest("http://localhost:3500/tasks", "POST",
  //             {{"title", "C++ Post"}, {"body", "Hello World"}, {"userId",
  //             1}});
  //
  // makeRequest(
  //     "http://localhost:3500/tasks/073db503-bd16-45cc-b227-792e3217be1a",
  //     "PATCH", {{"status", "DONE"}});

  // makeRequest("https://jsonplaceholder.typicode.com/posts/1", "PUT",
  //             {{"title", "Updated"}, {"body", "PUT update"}, {"userId", 1}});
  //
  // makeRequest("https://jsonplaceholder.typicode.com/posts/1", "PATCH",
  //             {{"title", "Patched title"}});
  //
  // makeRequest(
  //     "http://localhost:3500/tasks/073db503-bd16-45cc-b227-792e3217be1a",
  //     "DELETE");

  return 0;
}
