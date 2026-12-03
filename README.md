# so_long

42 school `so_long` project: a small 2D top-down tile game written in C with MiniLibX. Collect every collectible on a `.ber` map and reach the exit.

![42](https://img.shields.io/badge/42-School-000000?style=flat-square&logo=42&logoColor=white)
![C](https://img.shields.io/badge/C-A8B9CC?style=flat-square&logo=c&logoColor=black)
[![License](https://img.shields.io/badge/license-GPL--3.0-blue?style=flat-square)](https://github.com/jukefr/so_long/blob/master/LICENSE)
[![Ko-fi](https://img.shields.io/badge/Ko--fi-Support-FF5E5B?style=flat-square&logo=ko-fi&logoColor=white)](https://ko-fi.com/cmoswipe)

## Requirements

- C compiler and `make`
- X11 development libraries (`libX11`, `libXext`) for MiniLibX on Linux

## Build and run

```bash
git clone https://github.com/jukefr/so_long.git
cd so_long
make
./so_long maps/map1.ber
```

Sample maps are in [`maps/`](./maps) (`map1.ber`, `map2.ber`, plus `invalid.ber` for map validation tests). Maps validate rectangular walls, required start/exit/collectible tiles, and path reachability before opening the window.

## License

GPL-3.0-or-later. See [LICENSE](./LICENSE).
