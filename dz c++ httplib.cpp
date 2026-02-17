#include <iostream>
#include "httplib.h"
#include <fstream>

using namespace httplib;
using namespace std;

class Car {
private:
	string savedPower;
	string savedModel;
	string savedMark;
	string savedVIN;
	string savedColor;
public:
	Car(string Power, string Model, string Mark, string VIN, string Color) {
		savedPower = Power;
		savedModel = Model;
		savedMark = Mark;
		savedVIN = VIN;
		savedColor = Color;
	}

	void SaveCar() {
		ofstream file("savedCars.txt", ios::app);
		file << "Power: " + savedPower + ", Model: " + savedModel + ", Mark: " + savedMark + ", VIN: " + savedVIN + ", Color: " + savedColor + "\n";
	}
};

string localSavedPower;
string localSavedModel;
string localSavedMark;
string localSavedVIN;
string localSavedColor;

int main()
{
	Server server;
	server.Get("/", [](const Request&, Response& res)
		{
			ifstream file("public/index.html");
			stringstream st;
			if (file.is_open())
			{
				st << file.rdbuf();
				res.set_content(st.str(), "text/html");
			}
			else {
				res.set_content("Error", "text/plain");
			}
		});

	server.Post("/hello", [](const Request& req, Response& res) {
		if (req.has_param("power") && req.has_param("model") && req.has_param("mark") && req.has_param("VIN") && req.has_param("color"))
		{
			localSavedPower = req.get_param_value("power");
			localSavedModel = req.get_param_value("model");
			localSavedMark = req.get_param_value("mark");
			localSavedVIN = req.get_param_value("VIN");
			localSavedColor = req.get_param_value("color");
			if (localSavedPower != "" && localSavedModel != "" && localSavedMark != "" && localSavedVIN != "" && localSavedColor != "") {
				Car car(localSavedPower, localSavedModel, localSavedMark, localSavedVIN, localSavedColor);
				car.SaveCar();
				cout << "Saved model (and everything else was also saved but this only shows model cuz yeah): " << localSavedModel << endl;
				res.set_content("Your car: Power: " + localSavedPower + ", Model: " + localSavedModel + ", Mark: " + localSavedMark + ", VIN: " + localSavedVIN + ", Color: " + localSavedColor, "text/plain");
			}
			else {
				res.set_content("Some of the data was not provided", "text/plain");
			}
		}
		else {
			res.set_content("Some of the data was not provided", "text/plain");
		}
		});

	cout << "Server running at port 8080" << endl;
	server.listen("0.0.0.0", 8080);
}
