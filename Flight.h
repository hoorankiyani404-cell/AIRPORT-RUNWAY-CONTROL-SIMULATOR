#pragma once
#include <string>
#include <vector>
#include <stdexcept>
#include <utility>
struct Flight { std::string id, airline, type, status="Waiting", runway="-"; bool emergency=false; };
