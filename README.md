# Hey reader
This is as far as I got in creating a raytracer.
In case you're running windows, you can either turn MT off in Renderer.h like `#define MT 0` where it says `#define MT 1` .

In case you wanna build on it, I have a couple of ideas:
- A sky shader that takes a ray and returns a color. Could make all kinds of backgrounds for it.
- Transparency, you have one intersection point t, you can use the other intersection point to shoot a transparency ray. Alternatively you can code in refraction by bending the transparency ray (somehow)
- Texture mapping
- Moving it to the gpu with compute shaders (though I recommend using godot instead of extending this project)
- Reading the book, it's pretty dry but try to get as far as you can (I got to 30 pages😭)


Good luck skeleton!