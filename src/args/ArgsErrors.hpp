#pragma once

#include <stdexcept>
#include <string>
#include <utility>

class ArgsError : public std::runtime_error {
  protected:
	explicit ArgsError(std::string message) : std::runtime_error(std::move(message)) { }
};

class ParseError final : public ArgsError {
  public:
	explicit ParseError(std::string msg) : ArgsError("ParseError: " + msg) { }
};

class ValidationError final : public ArgsError {
  public:
	explicit ValidationError(std::string msg) : ArgsError("ValidationError: " + msg) { }
};
