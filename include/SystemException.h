#ifndef SYSTEMEXCEPTION_H
#define SYSTEMEXCEPTION_H
#include <stdexcept>

// Sistem hatalarýný yönetmek için std::runtime_error'dan public kalýtým alýr
class SystemException : public std::runtime_error {
public:
	const char* what();
};

#endif