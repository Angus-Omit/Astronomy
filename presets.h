// Generated from presets.json (NASA Exoplanet Archive 2026-12-06, NASA Target Star Catalog, Lowell astorb).
// NAN = not available in the source. Planet: Earth radii/masses. Star: solar units, K. Asteroid: km, kg.
#pragma once
#include <cmath>
#include <string>
#include <vector>
struct Body {
  std::string name;
  int parameter_set = 1;
  int num_stars = 1;
  int num_planets = 0;
  double mass = NAN;
  double radius = NAN;
  double orbital_period = NAN;   // days
  double semi_major_axis = NAN;  // AU
  double equilibrium_temperature = NAN; // K (stars: effective temperature)
  double light_years = NAN;
  double visual_magnitude = NAN;
};

inline std::vector<Body> planetPresets() { return {
  {"Kepler-452 b",1,1,1,NAN,1.63,384.843,1.046,265.0,1799.49,13.54},
  {"TRAPPIST-1 e",1,1,7,0.692,0.92,6.101,0.02925,249.7,NAN,17.02},
  {"Proxima Cen b",1,3,2,1.055,NAN,11.1846,0.04848,218.0,4.24,11.01},
  {"51 Peg b",1,1,1,193.8753,NAN,4.2308,0.052,1215.6,50.43,5.45},
  {"HD 209458 b",1,1,1,232.0159,15.5805,3.5247,0.04634,1448.0,157.54,7.65},
  {"55 Cnc e",1,2,7,7.99,1.875,0.7365,0.01544,1831.3,41.05,5.95},
  {"Kepler-186 f",1,1,5,NAN,1.17,129.9441,0.432,179.0,579.23,15.14},
  {"TOI-700 d",1,1,4,NAN,1.145,37.4235,0.1642,268.8,101.52,13.15},
  {"LHS 1140 b",1,1,2,5.6,1.73,24.7372,0.0946,226.0,48.88,14.15},
  {"WASP-12 b",1,3,1,467.2101,22.0256,1.0914,0.0234,2580.0,1393.49,11.57},
  {"Kepler-22 b",1,1,1,9.1,2.1,289.8639,0.812,279.0,634.84,11.75},
  {"GJ 1214 b",1,1,1,8.41,2.733,1.5804,0.01505,567.0,47.76,15.1},
  {"Kepler-10 b",1,1,3,3.24,1.47,0.8375,0.01685,2188.0,605.04,11.04},
  {"tau Cet f",1,1,3,3.93,NAN,636.13,1.334,NAN,11.75,3.5},
  {"eps Eri b",1,1,1,317.8284,NAN,2680.0,3.53,102.7,10.45,3.72},
  {"K2-18 b",1,1,2,8.92,2.37,32.9396,0.1429,284.0,124.03,13.48},
  {"TRAPPIST-1 b",1,1,7,1.374,1.116,1.5108,0.01154,366.0,NAN,17.02},
  {"Kepler-16 b",1,2,1,105.833,8.4493,228.776,0.7048,188.3,244.89,12.14},
  {"HD 189733 b",1,2,1,359.1479,12.6662,2.2186,0.03106,1101.7,64.46,7.67},
  {"WASP-121 b",1,1,1,371.8592,19.526,1.2749,0.02571,2409.0,880.29,10.51},
};}

inline std::vector<Body> starPresets() { return {
  {"Sun",1,1,8,1.0,1.0,NAN,NAN,5772.0,0.0,-26.74},
  {"Toliman",0,1,0,NAN,NAN,NAN,NAN,NAN,4.3,1.4},
  {"Rigil Kentaurus",0,1,0,NAN,NAN,NAN,NAN,NAN,4.3,0.0},
  {"GJ 411",1,1,2,0.3899,0.3685,NAN,NAN,3719.0,8.3,7.4},
  {"Epsilon Eridani",1,1,1,0.82,0.7591,NAN,NAN,5020.0,10.5,3.7},
  {"GJ 887",1,1,4,0.495,0.468,NAN,NAN,3688.0,10.7,7.3},
  {"61 Cygni A",0,1,0,NAN,NAN,NAN,NAN,NAN,11.4,5.2},
  {"61 Cygni B",0,1,0,NAN,NAN,NAN,NAN,NAN,11.4,6.0},
  {"Tau Ceti",1,1,3,0.783,NAN,NAN,NAN,NAN,11.9,3.5},
  {"Epsilon Indi A",1,3,1,0.8,0.713,NAN,NAN,4700.0,11.9,4.7},
  {"TRAPPIST-1",1,1,7,0.0898,0.1192,NAN,NAN,2566.0,NAN,17.02},
  {"Proxima Cen",1,3,2,0.1221,0.141,NAN,NAN,2900.0,4.24,11.01},
  {"Kepler-186",1,1,5,0.478,0.472,NAN,NAN,3788.0,579.23,15.14},
  {"55 Cnc",1,2,7,1.015,0.98,NAN,NAN,5198.0,41.05,5.95},
  {"HD 209458",1,1,1,1.23,1.19,NAN,NAN,6091.0,157.54,7.65},
  {"51 Peg",1,1,1,1.07,1.19,NAN,NAN,5761.0,50.43,5.45},
  {"Kepler-452",1,1,1,1.037,1.11,NAN,NAN,5757.0,1799.49,13.54},
  {"TOI-700",1,1,4,0.417,0.4104,NAN,NAN,3482.0,101.52,13.15},
  {"LHS 1140",1,1,2,0.1844,0.2159,NAN,NAN,3096.0,48.88,14.15},
  {"WASP-12",1,3,1,1.325,1.69,NAN,NAN,6265.0,1393.49,11.57},
  {"Kepler-16",1,2,1,0.6897,0.6489,NAN,NAN,4450.0,244.89,12.14},
  {"HD 189733",1,2,1,0.79,0.75,NAN,NAN,5052.0,64.46,7.67},
};}

inline std::vector<Body> asteroidPresets() { return {
  {"Ceres",1,1,0,6.395e+20,424.2,1680.81,2.76664,162.8,NAN,NAN},
  {"Pallas",1,1,0,1.294e+20,249.05,1683.07,2.76912,162.7,NAN,NAN},
  {"Juno",1,1,0,1.34e+19,116.95,1594.25,2.67082,165.7,NAN,NAN},
  {"Vesta",1,1,0,1.075e+20,234.15,1325.09,2.36104,176.2,NAN,NAN},
  {"Hygiea",1,1,0,7.065e+19,203.55,2041.65,3.14964,152.6,NAN,NAN},
  {"Psyche",1,1,0,1.7e+19,126.6,1827.73,2.9256,158.3,NAN,NAN},
  {"Eros",1,1,0,2.435e+16,14.271,643.22,1.45829,224.2,NAN,NAN},
  {"Patroclus",1,1,0,2.929e+18,70.45,4338.85,5.20623,118.7,NAN,NAN},
  {"Einstein",1,1,0,617300000000000.0,4.192,982.13,1.93368,194.7,NAN,NAN},
  {"Sagan",1,1,0,8631000000000000.0,10.1,1188.05,2.19532,182.7,NAN,NAN},
  {"Armstrong",1,1,0,77710000000000.0,2.101,1208.41,2.22032,181.7,NAN,NAN},
  {"Collins",1,1,0,180500000000000.0,2.783,1386.45,2.43338,173.6,NAN,NAN},
  {"Hawking",1,1,0,24010000000000.0,1.421,1235.08,2.25287,180.4,NAN,NAN},
  {"Apophis",1,1,0,168400000000.0,0.272,323.53,0.92232,281.9,NAN,NAN},
  {"Bennu",1,1,0,16540000000.0,0.125,436.37,1.12593,255.2,NAN,NAN},
  {"Ryugu",1,1,0,78790000000.0,0.211,474.69,1.19092,248.1,NAN,NAN},
  {"Itokawa",1,1,0,117600000000.0,0.241,556.54,1.32415,235.3,NAN,NAN},
  {"Varuna",1,1,0,2.251e+20,299.536,103736.36,43.20764,41.2,NAN,NAN},
  {"Amor",1,1,0,1601000000000.0,0.576,971.38,1.91954,195.4,NAN,NAN},
  {"Phaethon",1,1,0,138900000000000.0,2.55,523.61,1.27139,240.1,NAN,NAN},
};}

// ---- astronomical units (IAU nominal values) ----
namespace astro {
  constexpr double AU_KM = 149597870.7, LY_AU = 63241.077, PC_LY = 3.26156;
  constexpr double M_EARTH = 5.9722e24, M_JUP = 1.89813e27, M_SUN = 1.98841e30; // kg
  constexpr double R_EARTH = 6371.0, R_JUP = 71492.0, R_SUN = 695700.0;         // km
  inline double lyToPc(double ly) { return ly / PC_LY; }
  inline double lyToAU(double ly) { return ly * LY_AU; }
  inline double kgToEarth(double kg) { return kg / M_EARTH; }
  inline double kgToSun(double kg)   { return kg / M_SUN; }
  inline double kmToAU(double km)    { return km / AU_KM; }
}
