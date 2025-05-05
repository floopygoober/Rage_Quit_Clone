# Unreal Project Base 5.4.3

### ------------------  ESSENTIAL SETUP  ----------------------
_*All the "Essential Setup" section has been setup for you already!_ 

**Project Settings**  
Search "Virtual Textures"  
Enable Virtual Textures Support

**Plugins**  
Search "Water"  
Enable Virtual Textures Support

**DefaultEngine.ini**  
[/Script/Engine.RendererSettings]  
r.Nanite.AllowTessellation=1  
r.Nanite.Tessellation=1  

**Results Node**  
Enable Tessellation  
Use with Nanite 
 
### --------------  MATERIAL INSTANCE SETTINGS  ----------------
**_Must be adjusted for every MI!_**     
Material Property Overrides > Displacement Scaling >  
Magnitude > 2 or as needed ( is the max displacement )  
Center = 0

### --------------  TEXTURE PACKING FORMAT  ----------------

BaseColor [RGB] Opacity [A] ( BC7 )  
Metal [R] Height [G] Emissive [B] Roughness [A] ( BC7 )  
NormalDX [RGB] ( BC5 )  

### ---------------  SHADER FEATURE LIST  ---------------------

**[ 01 ]** Blend Layer Expansion ( x4 )  
**[ 02 ]** Vertex Painting or Procudural Dusting Blend Styles  
**[ 03 ]** Authored UVs or Projected UVs  
**[ 04 ]** Height Blending  
**[ 05 ]** Nanite Tesselation Displacement  
**[ 06 ]** PBR ( tweaking ) Color Recolor | Normal Intensity | etc...  


### ---------------------------------------------------------------

# Rage Quit
Rage Quit is a first-person, fast-paced, highly destructive Hack N’Smash Hammer Game. You play as the last human office worker in a soulless mega corporation to get replaced by a robot, but you have a Sledgehammer. Smash Your Way through a destructible office full of robot employees. Use your Sledgehammer and your environment to avoid perishing against the security bots as you descend the tower to confront the CEO who fired you.

### Documentation  
https://drive.google.com/drive/folders/16L8PIpwuHl1om6tN25Jk-emRuk_vNh0G?usp=sharing

### Gameplay Controls  
Action               | Keyboard Control  | Gamepad Control
---                  |---                |---
Move                 | WASD              | NA
Aim                  | Mouse Look        | NA
Light Attack         | Mouse L (click)   | NA
Heavy Attack         | Mouse L (Hold)    | NA
Dash                 | Shift             | NA

### Debug Controls  
Action               | Keyboard Control
---                  |---          
Heal                 | 1              
Level ReLoad         | 2                         
===================================================================
### Team Over Scope 
Chris Gomez, Project Manager, Chris@gntech.com
Lev Zitron, Programmer, lev@zitron.ca
Ben Glase, Programmer, pg27ben@vfs.com
Roman Karoly, Artist, gd76roman@vfs.com
Sam Lopez Tagle, Artist, gd76sam@vfs.com
Tomer Cohen, Level Designer, tomer.c133@gmail.com
===================================================================
Tips

In engine: Prototype > Levels >LeveldesignV2 > PL_Game
Smash everything the more you smash the more rage you get
throwable props and sliding props can currently destroy walls
===================================================================
Bugs

Bullets can still travel through some props and enemies
Jump dash is unintentional TEK (jump will be removed enjoy it while you can)
Rage mode does not delete items its just gives them so much force that they go to space instantly
Sometimes the heavy attack is less responsive sometimes even after a hold it doesn't fire
===================================================================
