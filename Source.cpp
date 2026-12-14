// bibl are un obiect intern Client
#include "httplib.h"
#include <nlohmann/json.hpp>

// using namespace std;
struct TestUser {
	std::string name, craft;

	NLOHMANN_DEFINE_TYPE_INTRUSIVE(TestUser, name, craft) // publica in clase!!!
};


int main()
{
	// http://api.open-notify.org/astros.json
	// httplib::Client client("http://api.open-notify.org");
	// if(auto result = client.Get("/astros.json")) {
	// 	std::cout << result->status << "\n";
	// 	//std::cout << result->body << "\n";
	// 	auto json = nlohmann::json::parse(result->body);
	// 	//std::string name = json["people"][2]["name"].get<std::string>();
	// 	//std::string craft = json["people"][2]["craft"].get<std::string>();
	// 	TestUser user = json["people"][2].get<TestUser>();
	// 	std::cout << user.name << " " << user.craft;
	// }

	// https://randomuser.me/api
	httplib::Client client("https://randomuser.me");
	if (auto result = client.Get("/api/")) {
		std::cout << result->status << "\n";
		std::cout << result->body << "\n";
	}
	return 0;
}