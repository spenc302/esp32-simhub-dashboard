#pragma once

// The dashboard UI only needs Arduino's String type for its update API.
// std::string provides the c_str() interface used by ui_manager.cpp.
#include <string>
using String = std::string;
