<div align="center">
  <h1>✨ Tempest ✨</h1>

  ![GitHub commit activity](https://img.shields.io/github/commit-activity/y/feeeeddmmmeee/tempest?style=for-the-badge&logoColor=%2366668D&labelColor=%23230f0f10&color=%2366668D)
  ![GitHub last commit](https://img.shields.io/github/last-commit/feeeeddmmmeee/tempest?style=for-the-badge&logoColor=%2366668D&labelColor=%23230f0f10&color=%2366668D)
  ![GitHub Repo stars](https://img.shields.io/github/stars/feeeeddmmmeee/tempest?style=for-the-badge&logoColor=%2366668D&labelColor=%23230f0f10&color=%2366668D)

  <b>A thunderstorm simulation in your terminal!</b> Written in C++ and Notcurses
</div>
<br>

Tempest is a command line application that generates cozy rain simulations with an occasional lightning flash right in your terminal emulator of choice while being fully customizable through CLI options.

![](.github/assets/tempest.webp)

## 🚀 Installation
### Arch Linux
You can install the latest Tempest release from the AUR by simply running:
```sh
yay -S tempest
tempest
```
You can alternatively install a development package referencing the latest commit in this repository:
```sh
yay -S tempest-git
tempest
```

### Nix Flake (Linux/Mac)
A Nix flake is available for this repository allowing you to preview it without installing:
```sh
nix run github:Feeeeddmmmeee/tempest
```
Or to install it on your system:
```sh
nix profile add github:Feeeeddmmmeee/tempest
tempest
```

### Building from source
If you don't want to or can't use Nix or the AUR you can always build tempest yourself. Start off by cloning the repository to your local machine and making sure you have all the [required dependencies](#-Dependencies):
```sh
git clone https://github.com/Feeeeddmmmeee/tempest
cd tempest
```
Then run one of the built in scripts to build the project and execute the binary:
```sh
./release-build # or ./debug-build - both are valid build scripts (though release is preferred for standard use)
./build/tempest
```
Optionally, install tempest systemwide:
```sh
sudo cmake --install build
tempest
```

## 📦 Dependencies
Note that the program versions are just the ones I happened to have on my machine at the time of writing and older ones will most likely work just fine.
- Cmake 4.4.5+ and a C++ 20 compiler
- Notcurses 3.0.17+

<br>

<p align="center">
  <img src="https://github.com/catppuccin/catppuccin/blob/main/assets/footers/gray0_ctp_on_line.png?raw=true">
  <br>
  <sub>Made with ❤️ by a human :3</sub>
</p>
