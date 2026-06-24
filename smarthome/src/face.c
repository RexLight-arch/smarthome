#include <Python.h>
#define WGET_CMD "wget http://192.168.66.137:8080/?action=snapshot -O /tmp/SearchFace.jpg"
#define FACE_FILE "/tmp/SearchFace.jpg"

void face_init(void)
{
	Py_Initialize();// 初始化
					// 将当前路径添加到sys.path中
	PyObject *sys = PyImport_ImportModule("sys");
	PyObject *path = PyObject_GetAttrString(sys, "path");
	PyList_Append(path, PyUnicode_FromString("."));

}
void face_final(void)
{
	// 关闭Python解释器
	Py_Finalize();

}
double face_category(void)
{
	double result=0.0;
	system(WGET_CMD);
	if(0 != access(FACE_FILE, F_OK))
	{
		printf("ERROR: %s not exist\n", FACE_FILE);
		return result;
	}
	// 导入face模块gcc face.c -o face -I /usr/include/python3.10/ -L /usr/lib/python3.10/ -lpython3.10
	PyObject *pModule = PyImport_ImportModule("face");
	if (!pModule)
	{
		PyErr_Print();
		printf("ERROR: failed to load face.py\n");
		goto FAILED_MODULE;
	}
	// 获取alibaba_face函数对象
	PyObject *pFunc = PyObject_GetAttrString(pModule, "alibaba_face");
	if (!pFunc || !PyCallable_Check(pFunc))
	{
		PyErr_Print();
		printf("ERROR: function alibaba_face not found or not callable\n");
		goto FAILED_FUNC;
	}
	// 调用alibaba_face函数并获取返回值
	PyObject *pValue = PyObject_CallObject(pFunc, NULL);
	if (!pValue)
	{
		PyErr_Print();
		printf("ERROR: function call failed\n");
		goto FAILED_VALUE;
	}
	if(!PyArg_Parse(pValue,"d",&result))//解析获取调用alibaba_face函数的返回值，转换成C语言模式
	{
		PyErr_Print();
		printf("Error:parse failed");
		goto FAILED_RESULT;
	}
	printf("result=%.2lf\n",result);
	// 释放所有引用的Python对象
FAILED_RESULT:
	Py_DECREF(pValue);
FAILED_VALUE:
	Py_DECREF(pFunc);
FAILED_FUNC:
	Py_DECREF(pModule);
FAILED_MODULE:


	return result;
}
