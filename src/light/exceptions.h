/*
===========================================================================
Converter error types shared by file and asset conversion operations.
===========================================================================
*/
#ifndef LIGHT_EXCEPTIONS_H
#define LIGHT_EXCEPTIONS_H

class Exception {
public:
	Exception( const char *msg ) : m_msg( msg ) {}
	virtual ~Exception() {}
	const char *m_msg;
};

class ParseException : public Exception {
public:
	ParseException( const char *msg ) : Exception( msg ) {}
};

class ParseErrorException : public ParseException {
public:
	ParseErrorException( const char *msg ) : ParseException( msg ) {}
};

#endif
