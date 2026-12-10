#include "_LoadShader.h"

_LoadShader::_LoadShader()
{
}

_LoadShader::~_LoadShader()
{
}

void _LoadShader::loadFile(const char* fileName, string& str)
{
    char tmp[1024];
    ifstream in(fileName);

    if (!in.is_open()) { cout << "Cannot open the file :" << fileName << endl; }
    else
    {
        while (!in.eof())
        {
            in.getline(tmp, 1024);
            str += tmp;
            str += '\n';
        } //end of while
        cout << str << endl; // for the debug
    }
}

unsigned int _LoadShader::loadShader(string& source, unsigned int mode)
{
    unsigned id;    //handler of the shader type

    const char* cSource; // to convert string to char array
    char error[1024];    // for the error log after compile

    id = glCreateShader(mode);  // create space for shader type
    cSource = source.c_str();

    glShaderSource(id, 1, &cSource, NULL);
    glCompileShader(id);

    glGetShaderInfoLog(id, 1024, NULL, error);

    cout << "Compile Status : \n" << error << endl;

    return id;
}

void _LoadShader::initShader(const char* vFileName, const char* fFileName)
{
    string source;  // to load the data

    loadFile(vFileName, source);    // read vertex shader
    vs = loadShader(source, GL_VERTEX_SHADER);

    source = "";

    loadFile(fFileName, source);    // read fragment shader
    fs = loadShader(source, GL_FRAGMENT_SHADER);

    program = glCreateProgram();    // program included bothe shader instructions (code)

    glAttachShader(program, vs);    // link shader code
    glAttachShader(program, fs);

    glLinkProgram(program);         // link shader code to the main program
}

void _LoadShader::cleanUp()
{
    glDetachShader(program, vs);
    glDetachShader(program, fs);

    glDeleteShader(vs);
    glDeleteShader(fs);

    glDeleteProgram(program);

}
