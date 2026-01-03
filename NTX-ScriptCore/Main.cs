using System;


public class Main
{
    public float FloatVar { get; set; }
    public Main()
    {
        Console.WriteLine("Main -");
    }

    public void PrintMessage()
    {
        Console.WriteLine("Hello");
    }
    public void PrintCustom(string msg)
    {
        Console.WriteLine(msg);
    }
}

