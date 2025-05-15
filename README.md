<a name="readme-top"></a>

# 

Morpheus Connection Information

Morpheus is our Linux server for which we will use frequently. To connect

1) Ensure you are on Weber State's network. Most of you will likely be off campus, and so use the Weber State VPN tool: https://www.weber.edu/help/kb/vpn_install.html

Links to an external site.

2) Use SSH to connect to Morpheus. I use PuTTY on Windows. If your OS has an ssh tool built in, you can use that. VS Code has an extension we will use soon too.

3) Connect to morpheus.users.weber.edu.
Your username is the first name letter + last name letter + last 5 of W#.  For example, if your name is John Smith and your W is W01234567, then your username is js34567.
Your password is your first name + cs!. In the prior example, your password is Johncs!

Please change your password once you connect with the passwd command.


VS Code Remote Explorer

To code remotely, I would recommend the following:

    In VS Code, install the Extension: Remote Explorer, by Microsoft.
    Also install Remote - SSH, by Microsoft.
    In the left sidebar, find the Remote Explorer icon. Then click on the + next to SSH:
    image.png
    In the Command Palette, enter your connection information (username@server)
    image-1.png
    Let it update a config file (I selected the one in my home directory)
    The config window should open with that information. Also to the left you should now see an entry for that server. Mouse over and select the arrow.
    image-2.png
    This will open a new Window. On first configuration, select the platform of Linux. The first time will also supply an SSH fingerprint. That's fine. Then enter your password.
    If it all worked, then click on the new file icon and Open Folder:
    image-3.png
    In the Command Palette, it should select your home folder on the Linux server. You will need to enter your password again.
    You should now see your directory. Let's test it. Create a new folder and label it cs6850-sum25:
    image-4.png
    Then in the left sidebar, find and open that directory. Click on the New File icon. Create a file called: "hello.cc". In it put code like the following:
    image-5.png
    Make sure to save it! If you have a circle in the tab, it's not saved. I've learned it's best to just select File->Auto Save
    Click on Terminal->New Terminal. In the Terminal frame, change to the directory: cd cs6850-sum25 and hit enter.
    Try to compile: g++ hello.cc -o hello.x
    Run it: ./hello.x


Edit: May 12 10:30 PM. The starter code has two problems. 1) The loops had int i instead of uint64_t i, which are needed for iterating 100 million times. 2) The type punning section needed cleanup. It wasn't actually copying a 64-bit value, just redefining the pointer type.

![p](https://github.com/bell-kevin/cs6850assignment1/blob/main/Screenshot%202025-05-14%20220825.png)

![p](https://github.com/bell-kevin/cs6850assignment1/blob/main/Screenshot%202025-05-14%20220859.png)

--------------------------------------------------------------------------------------------------------------------------
== We're Using GitHub Under Protest ==

This project is currently hosted on GitHub.  This is not ideal; GitHub is a
proprietary, trade-secret system that is not Free and Open Souce Software
(FOSS).  We are deeply concerned about using a proprietary system like GitHub
to develop our FOSS project. I have a [website](https://bellKevin.me) where the
project contributors are actively discussing how we can move away from GitHub
in the long term.  We urge you to read about the [Give up GitHub](https://GiveUpGitHub.org) campaign 
from [the Software Freedom Conservancy](https://sfconservancy.org) to understand some of the reasons why GitHub is not 
a good place to host FOSS projects.

If you are a contributor who personally has already quit using GitHub, please
email me at **bellKevin@pm.me** for how to send us contributions without
using GitHub directly.

Any use of this project's code by GitHub Copilot, past or present, is done
without our permission.  We do not consent to GitHub's use of this project's
code in Copilot.

![Logo of the GiveUpGitHub campaign](https://sfconservancy.org/img/GiveUpGitHub.png)

<p align="right">(<a href="#readme-top">back to top</a>)</p>
