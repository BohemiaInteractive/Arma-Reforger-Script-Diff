/*
===========================================
Do not modify, this script is generated
===========================================
*/

/*!
\addtogroup System
\{
*/

sealed class ParseHandle: pointer
{
	/*!
	Parses line from file referenced in `parser` and tokenizes it to the `outParsedTokens` array
	The token separator is always a space character
	\return Number of tokens on line, 0 if lineNumber is out of range
	*/
	proto external int ParseLine(int lineNumber, out array<string> outParsedTokens);
	//! Release the parser created by FileIO.BeginParse.
	proto external void EndParse();
}

/*!
\}
*/
