#pragma once
#include<_Common.h>

class _LoadShader
{
public:
	_LoadShader();
	~_LoadShader();

	void loadFile(const char*, string&); // read and load shader code
	unsigned vs, fs, program;
	unsigned int loadShader(string&, unsigned int);
	void initShader(const char*, const char*); // vertex shader and fragment shader
	void cleanUp();

};

