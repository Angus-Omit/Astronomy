#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <limits>
#include "presets.h"
using namespace std;

static void show(const char* label, double v) {
    if (std::isnan(v)) cout << "  " << label << ": (unknown)\n";
    else               cout << "  " << label << ": " << v << "\n";
}

void printBody(const Body& b, char kind) {
    cout << "\n== " << b.name << " ==\n";
    if (kind == 'P') {            // planet: Earth and Jupiter units
        show("mass (Earth masses)", b.mass);
        if (!std::isnan(b.mass)) show("mass (Jupiter masses)", b.mass * astro::M_EARTH / astro::M_JUP);
        show("radius (Earth radii)", b.radius);
        if (!std::isnan(b.radius)) show("radius (Jupiter radii)", b.radius * astro::R_EARTH / astro::R_JUP);
    } else if (kind == 'S') {     // star: solar units
        show("mass (solar masses)", b.mass);
        show("radius (solar radii)", b.radius);
    } else {                      // asteroid: mass is an estimate (kg); show vs Earth and Sun
        show("mass estimate (kg)", b.mass);
        if (!std::isnan(b.mass)) { show("  = Earth masses", astro::kgToEarth(b.mass)); show("  = solar masses", astro::kgToSun(b.mass)); }
        show("radius (km)", b.radius);
        if (!std::isnan(b.radius)) show("  = AU", astro::kmToAU(b.radius));
    }
    show("orbital period (days)", b.orbital_period);
    show("semi-major axis (AU)", b.semi_major_axis);
    show(kind == 'S' ? "effective temperature (K)" : "temperature (K)", b.equilibrium_temperature);
    if (!std::isnan(b.light_years)) {
        show("distance (light-years)", b.light_years);
        show("distance (parsecs)", astro::lyToPc(b.light_years));
        show("distance (AU)", astro::lyToAU(b.light_years));
    }
    show("visual magnitude", b.visual_magnitude);
}

// Pick one preset (1..n) or 0 for a blank custom body.
Body choose(const vector<Body>& presets, const string& kind) {
    cout << "\nExample " << kind << "s (0 = start from scratch):\n";
    for (size_t i = 0; i < presets.size(); ++i)
        cout << "  " << i + 1 << ") " << presets[i].name << "\n";
    int pick = -1;
    while (pick < 0 || pick > (int)presets.size()) {
        cout << "> ";
        if (!(cin >> pick)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); pick = -1; }
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (pick == 0) {
        Body b; cout << kind << " name: "; getline(cin, b.name); return b;
    }
    return presets[pick - 1];   // user can still edit the copy below
}

void editBody(Body& b, char kind) {
    int c = -1;
    while (c != 0) {
        printBody(b, kind);
        cout << "\n1) Mass  2) Radius  3) Distance (AU)  4) Temperature  0) Done\n> ";
        if (!(cin >> c)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); continue; }
        switch (c) {
            case 1: cout << "Mass: ";        cin >> b.mass; break;
            case 2: cout << "Radius: ";      cin >> b.radius; break;
            case 3: cout << "Distance: ";    cin >> b.semi_major_axis; break;
            case 4: cout << "Temperature: "; cin >> b.equilibrium_temperature; break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    cout << "Create a system!\n";
    Body star = choose(starPresets(), "star");
    editBody(star, 'S');

    int type = 0;
    vector<Body> system;
    while (type != 3) {
        cout << "\nAdd to the system: 1) Planet  2) Asteroid  3) Finish\n> ";
        if (!(cin >> type)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); continue; }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (type == 1)      { Body p = choose(planetPresets(), "planet");     editBody(p, 'P'); system.push_back(p); }
        else if (type == 2) { Body a = choose(asteroidPresets(), "asteroid"); editBody(a, 'A'); system.push_back(a); }
    }
    cout << "\nYour system around " << star.name << " has " << system.size() << " bodies.\n";
    return 0;
}
