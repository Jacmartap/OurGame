#pragma once
#include<_Common.h>

class _LoadShader
{
public:
	_LoadShader();
	~_LoadShader();

	void loadFile(const char*, string&); // read and load shader code
	unsigned vs = 0;
	unsigned fs = 0;
	unsigned program = 0;
	unsigned int loadShader(string&, unsigned int);
	void initShader(const char*, const char*); // vertex shader and fragment shader
	void cleanUp();

};

