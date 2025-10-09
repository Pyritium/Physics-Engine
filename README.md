# 3D Impulse based Physics/Rendering Engine

This project is a very prototype version of a 3D physics engine focusing on impulse based physics. As it stands it's currently **UNFINISHED**, and doesn't have rotational impulse functionality implemented-- so use with caution! it is VERY buggy! 
It currently supports fundamental features such as render updates, gravity, and collision handling with a bare-bones approach. The physics core is implemented entirely in-house! But I did use a few libraries to help compile & build this project.

As of now, the engines features primarily consist of:
* A dynamic rendering pipeline w/ deltastepping to appropriate & approximate physics calculations based on deltatime
* SAT & EJK-EPA collision algorithms for objects
* Primitive texture rendering on objects
* Object preset shapes

The libraries involved in the creation of this engine:
* OpenGL
* Eigen (experimentally, for texture wrapping but never came to fruition)
* GLFW
* GLM
* GLAD (a tiny bit)
* KHR
* STB



Current roadmap if the project is to be picked up again:
- [ ] LSCM rendering for textures
- [ ] Impulse based physics
