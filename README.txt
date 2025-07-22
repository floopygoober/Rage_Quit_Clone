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

Needed specs:
Operating System:
Windows® 10 64-bit or later 

Windows Minimum System Requirements:
Processor (CPU): CPU AMD-FX-6300 or Intel Core i5 xxx
Graphics (GPU): NVIDIA GeForce GTX 1660 TI
Video Memory (VRAM): 6 GB
Memory (RAM): 16 GB
DirectX: Version 11
Hard Disk Drive: 20 GB storage space
Keyboard, mouse, and speakers

Windows Recommended System Requirements:
Processor (CPU): Intel(R) Xeon(R) W-2245 CPU @ 3.90GHz   3.91 GHz
Graphics (GPU): NVIDIA Quadro RTX 5000
Video Memory (VRAM): 8GB
Memory (RAM): 32GB
DirectX: Version 11
Hard Disk Drive: 20 GB storage space
Keyboard, mouse, and speakers
 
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
Rage Quit is a fast-paced first-person Melee combat game set in a soulless 90s-style mega-corporate tower, where you play as the last human employee. 
After being fired by email, you grab your sledgehammer and go on a rampage. With physics-driven movement, a Rage-fueled combat system, and a destructible 
environment that reacts to every hit. Players must smash through hordes of robotic coworkers, break through shielded defenses and creatively manipulate props
 and hazards to fight their way up floor by floor to confront the robotic CEO. Every swing powers your Rage Meter, every shattered object is a stepping stone to power, 
and your hammer is your weapon, your defense, and your key to progression.

###Naming Convention
https://docs.google.com/document/d/1WDQOAQtir1g5ecXpgvvYc3OT82igZu7f1jgOTkLGmKM/edit?tab=t.0

### Documentation  
https://drive.google.com/drive/folders/16L8PIpwuHl1om6tN25Jk-emRuk_vNh0G?usp=sharing

## Feedback Forms
https://docs.google.com/spreadsheets/d/1N_RoC1SD2cQJbyTD4kxkPB1EDMUsmR92nZalgRR3-kQ/edit?gid=1958302819#gid=1958302819\

##Milestone Reports
M1: https://docs.google.com/document/d/1JVdL3n4tLxn8DvpffH42mrZnO3TG8TSBbv6qtJaCZOI/edit?usp=sharing
M3:https://docs.google.com/document/d/1pwJW4JQnPWNb7_PCHw56Hqi69QmnGyXzmGlgZofmbnA/edit?tab=t.0
Alpha:https://docs.google.com/document/d/11EPQ8FSM0T0AV4u_bwhzIMhjVxNMak6GkP5klF9qLPk/edit?usp=sharing

## Level Design Factors
https://docs.google.com/document/d/1ehc-OdcEjhZ-r4bKV2TPgCoMvgrhyriVntRf9aBeU7U/edit?usp=sharing

## 2dLayout
https://drive.google.com/file/d/1OYD335yfWFqh2Vw1Hncqp9WqU3hGf859/view?usp=sharing

### Gameplay Controls  
Action               | Keyboard Control  | Gamepad Control
---                          |---                             |---
Move                    | WASD                     | NA
Aim                       | Mouse Look          | NA
Light Attack         | Mouse L (click)    | NA
Heavy Attack       | Mouse L (Hold)    | NA
Dash                    | Shift                         | NA
Parry                    | Mouse R (click)    | NA
Pause                  | P /Esc                     | NA

### Debug Controls  
Action                              | Keyboard Control
---                                     |---          
Heal                                | 1              
Instant Rage                  | 2 
Exit to Main Menu        | 3
Debug Tools Menu     | /       
Noclip                             | N
Kill Bubble                     | K
GodMode                      |G

### Debug Menu Options ###
---
No Clip
God Mode
Beat 1,2,3 teleport
Instant Heal
Instant Rage
  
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
Charge attack is the best mobility, there is some fun tech that allows players to dash while
 mid air for more controll and Climb walls. none of this is game Breaking, so we like it
===================================================================
Bugs

Dashing while in noclip turns back on gravity and your still in noclip XD
Bots can still push eachother off the Nav Mesh and they get stuck
when using the teleport debug if you go back to a cleaned up room it wont restart
Die in Rage mode keep rage music going
Vending mechine has one polygone that lingers
Skip main cutescean doesnt work in build Right now (works great in editor)

===================================================================
