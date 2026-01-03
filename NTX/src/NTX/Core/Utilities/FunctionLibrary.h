#pragma once


namespace FunctionLibrary
{
	template<class T>
	void Do_N(int Index,T Func)
	{
		for (int i = 0; i < Index; i++)
		{
			Func();
		}
	}


	std::string wstring_to_utf8(const std::wstring& wstr);
	std::string RightString(const std::string& str,const std::string& right);
}
