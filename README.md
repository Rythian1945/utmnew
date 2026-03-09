# Pth Finding with Godot and D* 
Godot 4.5.

## Contents
*
## Usage - Template

To use this template, 

Now, you can build the project with the following command:

```shell
scons
```


## Important Notes

-This is like very important. Eventually, we have to seperate the C++ code from Godot as much as possible. Unlike Unreal, Godot is a much smaller engine. Everything runs in its editor main loop. In Unreal, C++ code runs inside a massive multithreaded engine with huge memory pools. Unreal hides architectural inefficiencies extremely well. Godot makes inefficiencies immediately visible. In conclusion, to make this project multithreaded, we have to unlink as many classes as possible from Godot.

