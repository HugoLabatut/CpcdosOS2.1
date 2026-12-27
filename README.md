# Cpcdos OS2.1 co-kernel source code.

![](https://cpcdos.net/user/themes/cpcdos/images/logo.png)

This is the official repository for the co-kernel Cpcdos OSx.
This version will be maintained until the release of version [OS2.2](https://github.com/SPinti-Software/CpcdosOS2.2). (Without FreeDos)

This repository was created on 15 July 2011.
The source code was officially released on 09 January 2021.

#### Information
The project has been cleaned up, all **prototype elements** that no longer work such as boot, GDT, low memory management ...etc, have been removed from the project! Our apologies if there are any bits or comments mentionning them in the code or any copyrighted parts, you can ignore them. This version runs on top of FreeDOS. This will be adjusted on the next major version (OS2.2)

Platform  | Build Status
 --- | --- 
Windows | [![Build status](https://ci.appveyor.com/api/projects/status/nfkdxmis9s2s4d4s?svg=true)](https://ci.appveyor.com/project/Maeiky/cpcdosos2-1)

## How to contribute
- Create a fork of the repository on your GitHub account.
- Make your contribution. Don't forget to test your code before commiting (see the paragraph on compilation below).
- Push your changes to your fork.
- Create a pull-request. AppVeyor will make sure that everything is fine. The repository owners will check if everything works as expected, if so, they'll merge your contribution as soon as possible!

## How to compile
### With GNU Make (recommended)
 - You need a **DJGPP** toolchain (GCC 10). FreeBASIC is no longer required. The one shipped with [CWC](https://github.com/VLiance/Cwc) works (`Toolchain\VLianceTool\DJGPP_RT\DJGPP_RT-10.2.0.4`).
 - You also need **GNU Make** and a POSIX shell (MSYS2, Git Bash + make, or Linux).
 - If your toolchain is not at the default path set in `config.mk`, create `config.local.mk` containing: `DJGPP_ROOT = C:/path/to/DJGPP_RT-10.2.0.4`
 - From the repository root:
   - `make config` checks the setup;
   - `make -j4` builds `out/CPCLDR.EXE`;
   - `make install` copies the binary to `bin/`. Add `INSTALL_DIR=...` to target another folder, such as the VM disk.
 - Objects and libraries go to `out/`. The `.a` files tracked in the repository are left untouched.

### With CWC (legacy)
 - Download and install the latest version of [CWC](https://github.com/VLiance/Cwc)
 - Then simply run `OS2.1\_Make_CpcDos_.cwMake` _associated with CWC_ file
 - These files date from the FreeBASIC kernel: they no longer build the current one.

### Run Cpcdos in QEMU
No disk to mount, and VMware is not needed.
 - Install [QEMU](https://www.qemu.org/download/#windows) and Python 3. On Windows, enable the "Windows Hypervisor Platform" feature, otherwise emulation is very slow.
 - In `config.local.mk`, set the VMware disk of an existing Cpcdos VM: `VMDK = C:/path/to/disk.vmdk`. It is only read, then copied to `vm/cpcdos.img`.
 - `make qemu` builds the kernel if needed, copies it into the image and boots Cpcdos.
 - `make virtualbox` does the same in [VirtualBox](https://www.virtualbox.org/), with its own copy of `vm/cpcdos.img`. The "Cpcdos" machine is created the first time, in `VirtualBox VMs` in your home folder; change its settings in VirtualBox afterwards. Only the kernel is updated on each run: to take the whole image again, delete the machine and its files. Power it off before running the command again. Other install folder: `VBOX_DIR` in `config.local.mk`.
 - `make vm-put SRC=bin/KRNL/KRNL.CPC DEST=/CPCDOS/KRNL/KRNL.CPC` copies a file into the image, `make vm-get` does the reverse. Close QEMU first.
 - `make vm-trace SCRIPT=my_script.CPC` runs a script and saves its trace in `out/`.
 - `make vm-compare SCRIPT=my_script.CPC` runs the script line by line, then as bytecode, and compares the traces; `make noyau-test` replays every script that has a reference trace (several minutes).
 - `make pixels-test` checks in QEMU that the assembly pixel loops produce the same images as their C reference, then prints their speed.
 - `make socle-test` checks the kernel's C++ strings in QEMU. The move of the kernel from FreeBASIC to C++ is described in [PORTAGE.md](OS2.1/Cpcdos/PORTAGE.md) (in French).
 - `make qemu` exposes the disk as SATA, which reads much faster. To go back to IDE, set `QEMU_DISK` in `config.local.mk` (see `config.mk`).
 - To start again from the original disk: delete `vm/cpcdos.img`, then run `make vm-image`.
 - With Windows acceleration, a reboot requested from Cpcdos (`SYS/ /REBOOT`) closes QEMU. Run `make qemu` again.
 - The kernel reads time from the CPU cycle counter. If you hit a clock problem, `SET CPCDOS_CLOCK=DOS` before `CPCLDR.EXE` goes back to the DOS clock.
 - The kernel halts the CPU when it has nothing to do. `SET CPCDOS_IDLE=OFF` before `CPCLDR.EXE` turns this off.
 - The desktop only sends changed lines to the screen. `SET CPCDOS_ZONES=OFF` before `CPCLDR.EXE` sends the whole screen every frame.

### Then
 - Make sure you have an [editable] virtual machine (https://github.com/VLiance/VW_Viewer) or a bootable drive with Cpcdos installed (Cpcdos Tutorial [No1](https://www.youtube.com/user/cpcdososx) [No2](https://www.youtube.com/channel/UCkFCPxJF7ZzmWxW4i5WavCA/videos))
 It is recommended to use [VMware workstation player 16](https://my.vmware.com/fr/web/vmware/downloads/details?downloadGroup=PLAYER-1610&productId=1039&rPId=55794) make sure that you don't have the pro version on your machine, as you may have less options to configure your network card.
   Feel free to use an older Cpcdos VM already configured to make the update process easier.
 - Simply copy the newly generated `CPCLDR.EXE` file into your `CPCDOS` directory
 - Run it with your OS !
 
## How to participate in the project
Join the [Cpcdos discord](https://discord.com/invite/3Qm8xDp)

## Official links
- [Website - cpcdos.net](https://cpcdos.net)
- [Forum - developpez.net](https://www.developpez.net/forums/f2044/systemes/autres-systemes/cpcdos) :warning: the forum is in french :warning:

## Update
- From [our website](https://cpcdos.net).
- Directly from your CpcdosC+ console: `sys/ /update-get-install`

## Releases note
 - News into [Version.txt](https://github.com/SPinti-Software/CpcdosOS2.1/blob/dev/OS2.1/Cpcdos/Version.txt)

## Developer(s)
 - Sébastien FAVIER - Designer of Cpcdos since 2011 - Father of CraftyOS & GoatOS
 
### Main contributors
 - Mickael BANVILLE ([Maeiky](https://github.com/Maeiky)) - Main SDK contributor (CWC, ExeLoader, OpenGL / GZE, VM-Viewer).
 - Meaxy - ElieOS and Operating system experimentations
 - Chrapati - Hexac System + Tutorials and help for the community 

### Ultima testers & OS Cpcdos developers
 - Léo VACHET - One of the fathers of CraftyOS/GoatOS
 - Timothée LUSSIAUD - Another fathers of CraftyOS/GoatOS
 - Simon MICHENAUD ([SimonDevelop](https://www.simon-micheneau.fr/about)) - Main backend integrator of the website.
 - Esteban CADIC ([Estylo](https://systeme.developpez.com/actu/97935/Apprendre-a-integrer-Cpcdos-Raspberry-Pi-Arduino-une-proposition-de-Estylos/)) - Main moderator of the [Discord group](https://discord.com/invite/3Qm8xDp)
 - 04Kylian - FireFlyOS
 - Nadir - MineOSX
 - PokeCraft - LeviathanOS
 - iplux - protonOS
 - FicelleYTB
 - Climax
 - D3nX
 - Léo ENDOR
 - NiceY0mi - NoobOS
 - vip181 - VactOS
 - Climoux - WondorOS

[You can find a more complete list of the contributors here](https://cpcdos.net/fr/contributors)

Most of the above systems are open source.

### Acknowledgements & Contributions
 - [Keyboard-Slayer](https://github.com/Keyboard-Slayer)
 - [d0p1](https://github.com/d0p1s4m4)
 - [supercyp](https://github.com/Supercip971)
 - [Monax](https://github.com/sleepy-monax)
 - [alexbelm48](https://github.com/alexbelm48)
 - [PolentesAxel](https://github.com/PolentesAxel)
 
 
_Contributor & ex-contributor members, if your name is missing, feel free to add or modify your nickname_.
