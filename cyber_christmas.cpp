#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <windows.h>

#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

struct RGB {
    int r;
    int g;
    int b;
    bool operator!=(const RGB &other) const {
        return r != other.r || g != other.g || b != other.b;
    }
};

struct RainDrop {
    int col;
    int headY;
    int length;
    int speed;
};

struct SkySparkle {
    int row;
    int col;
    int phase;
};

int clampVal(int value) {
    if (value < 0) return 0;
    if (value > 255) return 255;
    return value;
}

RGB scaleRGB(RGB color, double factor) {
    return {
        clampVal(static_cast<int>(color.r * factor)),
        clampVal(static_cast<int>(color.g * factor)),
        clampVal(static_cast<int>(color.b * factor))
    };
}

RGB blendRGB(RGB a, RGB b, double t) {
    if (t < 0.0) t = 0.0;
    if (t > 1.0) t = 1.0;
    return {
        clampVal(static_cast<int>(a.r + (b.r - a.r) * t)),
        clampVal(static_cast<int>(a.g + (b.g - a.g) * t)),
        clampVal(static_cast<int>(a.b + (b.b - a.b) * t))
    };
}

std::string ansiRGB(RGB c) {
    return "\033[38;2;" + std::to_string(c.r) + ";" + std::to_string(c.g) + ";" + std::to_string(c.b) + "m";
}

int getTreeHalfWidth(int row) {
    if (row < 3 || row > 18) return -1;
    if (row <= 6) return (row - 3) * 2 + 1;
    if (row <= 12) return (row - 7) * 2 + 4;
    return (row - 13) * 2 + 8;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD consoleMode = 0;
    GetConsoleMode(consoleHandle, &consoleMode);
    consoleMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(consoleHandle, consoleMode);

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    const int HEIGHT = 27;
    const int WIDTH = 66;
    const int CENTER_X = 33;

    bool clearMask[HEIGHT][WIDTH];
    for (int r = 0; r < HEIGHT; ++r) {
        for (int c = 0; c < WIDTH; ++c) {
            clearMask[r][c] = false;
            if (r == 0 || r >= 19 || c <= 1 || c >= WIDTH - 2) {
                clearMask[r][c] = true;
            }
        }
    }
    for (int r = 1; r <= 2; ++r) {
        for (int c = CENTER_X - 5; c <= CENTER_X + 5; ++c) {
            clearMask[r][c] = true;
        }
    }
    for (int r = 3; r <= 18; ++r) {
        int hw = getTreeHalfWidth(r);
        for (int c = CENTER_X - hw - 3; c <= CENTER_X + hw + 3; ++c) {
            if (c >= 0 && c < WIDTH) {
                clearMask[r][c] = true;
            }
        }
    }

    std::vector<RainDrop> rain(24);
    for (int i = 0; i < 24; ++i) {
        rain[i].col = 2 + (std::rand() % (WIDTH - 4));
        rain[i].headY = std::rand() % 18;
        rain[i].length = 3 + (std::rand() % 4);
        rain[i].speed = 1 + (std::rand() % 2);
    }

    std::vector<SkySparkle> sparkles;
    for (int i = 0; i < 18; ++i) {
        int sr = 1 + (std::rand() % 17);
        int sc = 3 + (std::rand() % (WIDTH - 6));
        if (!clearMask[sr][sc]) {
            sparkles.push_back({sr, sc, std::rand() % 20});
        }
    }

    const std::vector<RGB> ornamentPalette = {
        {255, 75, 190},
        {60, 240, 255},
        {255, 215, 70},
        {255, 90, 110},
        {195, 120, 255}
    };
    const std::vector<std::string> ornamentGlyphs = {"◆", "✦", "{", "}", "@", "#", "$", "%"};
    const std::vector<std::string> spinnerGlyphs = {"|", "/", "-", "\\"};
    const std::string glitchChars = "01#$%@&<>?[]{}";
    const std::string greetingText = "cout << \"MERRY CHRISTMAS!\" << endl;";
    const std::string signatureText = "from lania";
    const std::string binaryRibbon = "01001101 01000101 01010010 01010010 01011001 00100000 01011000 01001101 01000001 01010011  ::  ";

    system("cls");
    std::cout << "\033[?25l" << std::flush;

    int frame = 0;
    while (true) {
        std::string grid[HEIGHT][WIDTH];
        RGB colorGrid[HEIGHT][WIDTH];

        for (int r = 0; r < HEIGHT; ++r) {
            for (int c = 0; c < WIDTH; ++c) {
                grid[r][c] = " ";
                colorGrid[r][c] = {0, 0, 0};
            }
        }

        for (const auto &sp : sparkles) {
            double glow = 0.35 + 0.65 * (0.5 + 0.5 * std::sin(frame * 0.22 + sp.phase));
            grid[sp.row][sp.col] = (glow > 0.82) ? "✧" : "·";
            colorGrid[sp.row][sp.col] = scaleRGB({150, 225, 255}, glow);
        }

        for (auto &drop : rain) {
            for (int k = 0; k < drop.length; ++k) {
                int y = drop.headY - k;
                if (y >= 1 && y < 19 && !clearMask[y][drop.col]) {
                    grid[y][drop.col] = ((y + drop.col + frame / 2) % 2 == 0) ? "1" : "0";
                    if (k == 0) {
                        colorGrid[y][drop.col] = {130, 255, 210};
                    } else if (k == 1) {
                        colorGrid[y][drop.col] = {35, 165, 125};
                    } else {
                        colorGrid[y][drop.col] = {16, 80, 68};
                    }
                }
            }
            if (frame % drop.speed == 0) {
                drop.headY++;
                if (drop.headY - drop.length > 18) {
                    drop.headY = 1;
                    drop.col = 2 + (std::rand() % (WIDTH - 4));
                    drop.length = 3 + (std::rand() % 4);
                }
            }
        }

        double starPulse = 0.65 + 0.35 * std::sin(frame * 0.32);
        RGB goldBright = blendRGB({255, 200, 60}, {255, 250, 210}, starPulse);
        RGB goldSoft = scaleRGB({255, 210, 85}, starPulse);

        grid[1][CENTER_X] = (frame % 4 < 2) ? "│" : "✧";
        colorGrid[1][CENTER_X] = goldSoft;
        grid[1][CENTER_X - 2] = (frame % 4 < 2) ? "·" : " ";
        colorGrid[1][CENTER_X - 2] = goldSoft;
        grid[1][CENTER_X + 2] = (frame % 4 < 2) ? "·" : " ";
        colorGrid[1][CENTER_X + 2] = goldSoft;

        grid[2][CENTER_X - 2] = (frame % 2 == 0) ? "✧" : "·";
        colorGrid[2][CENTER_X - 2] = goldSoft;
        grid[2][CENTER_X - 1] = "─";
        colorGrid[2][CENTER_X - 1] = goldSoft;
        grid[2][CENTER_X] = "✦";
        colorGrid[2][CENTER_X] = goldBright;
        grid[2][CENTER_X + 1] = "─";
        colorGrid[2][CENTER_X + 1] = goldSoft;
        grid[2][CENTER_X + 2] = (frame % 2 == 0) ? "✧" : "·";
        colorGrid[2][CENTER_X + 2] = goldSoft;

        for (int r = 3; r <= 18; ++r) {
            int hw = getTreeHalfWidth(r);
            bool isCorner = (r == 6 || r == 12 || r == 18);

            for (int c = CENTER_X - hw; c <= CENTER_X + hw; ++c) {
                double distNorm = (hw > 0) ? static_cast<double>(std::abs(c - CENTER_X)) / hw : 0.0;
                double wave = 0.5 + 0.5 * std::sin(r * 0.45 - c * 0.18 - frame * 0.22);

                if (c == CENTER_X - hw) {
                    grid[r][c] = isCorner ? "✧" : "/";
                    colorGrid[r][c] = isCorner ? goldBright : blendRGB({45, 220, 140}, {80, 245, 255}, wave);
                } else if (c == CENTER_X + hw) {
                    grid[r][c] = isCorner ? "✧" : "\\";
                    colorGrid[r][c] = isCorner ? goldBright : blendRGB({45, 220, 140}, {80, 245, 255}, wave);
                } else if ((r * 2 + c) % 11 == 0 && r > 3) {
                    double shimmer = 0.5 + 0.5 * std::sin(c * 0.5 - frame * 0.35);
                    grid[r][c] = (shimmer > 0.78) ? "✧" : "~";
                    colorGrid[r][c] = blendRGB({255, 185, 65}, {255, 245, 195}, shimmer);
                } else if ((r * 17 + c * 11) % 15 == 0 && c > CENTER_X - hw + 1 && c < CENTER_X + hw - 1) {
                    int idx = (r * 3 + c * 5) % static_cast<int>(ornamentPalette.size());
                    int glyphIdx = (r + c + frame / 10) % static_cast<int>(ornamentGlyphs.size());
                    double pulse = 0.55 + 0.45 * std::sin(frame * 0.28 + r * 0.7 + c * 0.4);
                    grid[r][c] = ornamentGlyphs[glyphIdx];
                    colorGrid[r][c] = blendRGB(scaleRGB(ornamentPalette[idx], pulse), {255, 255, 255}, pulse > 0.92 ? 0.45 : 0.0);
                } else {
                    int bitVal = (r * 5 + c * 3 + (frame / 4)) % 2;
                    if ((r * 19 + c * 13 + frame) % 37 == 0) {
                        bitVal = 1 - bitVal;
                    }
                    grid[r][c] = bitVal ? "1" : "0";
                    RGB innerGreen = blendRGB({25, 210, 115}, {40, 215, 235}, wave * 0.55);
                    RGB edgeGreen = {18, 125, 72};
                    colorGrid[r][c] = blendRGB(innerGreen, edgeGreen, distNorm * 0.75);
                }
            }
        }

        std::string trunkTop = (frame % 8 < 4) ? "0x1" : "1x0";
        std::string trunkBot = (frame % 8 < 4) ? "101" : "010";
        RGB barkCol = {215, 145, 70};
        RGB trunkCodeCol = {255, 215, 110};
        grid[19][CENTER_X - 2] = "║";
        grid[19][CENTER_X + 2] = "║";
        grid[20][CENTER_X - 2] = "║";
        grid[20][CENTER_X + 2] = "║";
        colorGrid[19][CENTER_X - 2] = barkCol;
        colorGrid[19][CENTER_X + 2] = barkCol;
        colorGrid[20][CENTER_X - 2] = barkCol;
        colorGrid[20][CENTER_X + 2] = barkCol;
        for (int i = 0; i < 3; ++i) {
            grid[19][CENTER_X - 1 + i] = std::string(1, trunkTop[i]);
            colorGrid[19][CENTER_X - 1 + i] = trunkCodeCol;
            grid[20][CENTER_X - 1 + i] = std::string(1, trunkBot[i]);
            colorGrid[20][CENTER_X - 1 + i] = trunkCodeCol;
        }

        for (int c = 3; c < WIDTH - 3; ++c) {
            if (grid[20][c] == " ") {
                grid[20][c] = (c % 3 == 0) ? "·" : "─";
                colorGrid[20][c] = {60, 95, 115};
            }
        }

        auto placeGift = [&](int startCol, const std::string &boxText, RGB boxEdge, RGB boxInner, RGB bowCol) {
            int bowColPos = startCol + static_cast<int>(boxText.size()) / 2;
            grid[19][bowColPos] = "✧";
            colorGrid[19][bowColPos] = bowCol;
            for (size_t i = 0; i < boxText.size(); ++i) {
                grid[20][startCol + static_cast<int>(i)] = std::string(1, boxText[i]);
                colorGrid[20][startCol + static_cast<int>(i)] = (i == 0 || i == boxText.size() - 1) ? boxEdge : boxInner;
            }
        };

        placeGift(16, "{0xA}", {255, 85, 115}, {255, 220, 110}, {255, 220, 110});
        placeGift(23, "[#25]", {75, 230, 255}, {240, 250, 255}, {255, 110, 200});
        placeGift(38, "<::>", {255, 110, 210}, {255, 225, 120}, {80, 240, 255});
        placeGift(44, "{0xF}", {175, 130, 255}, {140, 255, 220}, {255, 215, 95});

        int ribbonLen = static_cast<int>(binaryRibbon.size());
        for (int c = 3; c < WIDTH - 3; ++c) {
            char ch = binaryRibbon[(c + frame) % ribbonLen];
            grid[21][c] = std::string(1, ch);
            colorGrid[21][c] = (ch == ':') ? RGB{80, 210, 220} : RGB{28, 92, 96};
        }

        int greetStart = (WIDTH - static_cast<int>(greetingText.size())) / 2;
        int cycle = frame % 110;
        int revealed = (cycle < 38) ? cycle : static_cast<int>(greetingText.size());
        for (size_t i = 0; i < greetingText.size(); ++i) {
            int colPos = greetStart + static_cast<int>(i);
            if (static_cast<int>(i) < revealed) {
                grid[23][colPos] = std::string(1, greetingText[i]);
                if (i >= 8 && i <= 25) {
                    double shine = 0.5 + 0.5 * std::sin(frame * 0.25 - i * 0.35);
                    colorGrid[23][colPos] = blendRGB({255, 205, 80}, {255, 252, 225}, shine);
                } else if (i < 4 || i >= 30) {
                    colorGrid[23][colPos] = {90, 230, 255};
                } else {
                    colorGrid[23][colPos] = {155, 185, 210};
                }
            } else {
                grid[23][colPos] = std::string(1, glitchChars[(i * 7 + frame * 3) % glitchChars.size()]);
                colorGrid[23][colPos] = {40, 145, 120};
            }
        }

        int sigStart = (WIDTH - static_cast<int>(signatureText.size())) / 2;
        double sigPulse = 0.5 + 0.5 * std::sin(frame * 0.22);
        RGB sparklePink = blendRGB({255, 105, 190}, {255, 235, 245}, sigPulse);
        RGB sparkleSoft = scaleRGB({255, 175, 220}, 0.5 + 0.5 * std::sin(frame * 0.22 + 1.5));

        grid[24][sigStart - 5] = "✧";
        colorGrid[24][sigStart - 5] = sparkleSoft;
        grid[24][sigStart - 3] = "✦";
        colorGrid[24][sigStart - 3] = sparklePink;
        for (size_t i = 0; i < signatureText.size(); ++i) {
            double grad = 0.5 + 0.5 * std::sin(frame * 0.18 - i * 0.45);
            grid[24][sigStart + static_cast<int>(i)] = std::string(1, signatureText[i]);
            colorGrid[24][sigStart + static_cast<int>(i)] = blendRGB({255, 125, 200}, {255, 230, 170}, grad);
        }
        grid[24][sigStart + static_cast<int>(signatureText.size()) + 2] = "✦";
        colorGrid[24][sigStart + static_cast<int>(signatureText.size()) + 2] = sparklePink;
        grid[24][sigStart + static_cast<int>(signatureText.size()) + 4] = "✧";
        colorGrid[24][sigStart + static_cast<int>(signatureText.size()) + 4] = sparkleSoft;

        RGB borderBase = {65, 145, 165};
        RGB borderGlow = {120, 225, 255};
        for (int c = 1; c < WIDTH - 1; ++c) {
            double edgeWave = 0.5 + 0.5 * std::sin(c * 0.15 - frame * 0.15);
            RGB bCol = blendRGB(borderBase, borderGlow, edgeWave * 0.45);
            grid[0][c] = "─";
            colorGrid[0][c] = bCol;
            grid[HEIGHT - 1][c] = "─";
            colorGrid[HEIGHT - 1][c] = bCol;
        }
        for (int r = 1; r < HEIGHT - 1; ++r) {
            grid[r][0] = "│";
            colorGrid[r][0] = borderBase;
            grid[r][WIDTH - 1] = "│";
            colorGrid[r][WIDTH - 1] = borderBase;
        }
        grid[0][0] = "╭";
        grid[0][WIDTH - 1] = "╮";
        grid[HEIGHT - 1][0] = "╰";
        grid[HEIGHT - 1][WIDTH - 1] = "╯";
        colorGrid[0][0] = borderGlow;
        colorGrid[0][WIDTH - 1] = borderGlow;
        colorGrid[HEIGHT - 1][0] = borderGlow;
        colorGrid[HEIGHT - 1][WIDTH - 1] = borderGlow;

        std::string topTag = "[ 0x1225 :: CYBER_XMAS ]";
        for (size_t i = 0; i < topTag.size(); ++i) {
            grid[0][3 + static_cast<int>(i)] = std::string(1, topTag[i]);
            colorGrid[0][3 + static_cast<int>(i)] = (i < 9) ? RGB{255, 210, 95} : RGB{110, 240, 255};
        }

        std::string statusTag = "[ LIVE " + spinnerGlyphs[frame % 4] + " ]";
        int statusStart = WIDTH - 3 - static_cast<int>(statusTag.size());
        for (size_t i = 0; i < statusTag.size(); ++i) {
            grid[0][statusStart + static_cast<int>(i)] = std::string(1, statusTag[i]);
            colorGrid[0][statusStart + static_cast<int>(i)] = (i == 7) ? RGB{255, 125, 200} : RGB{110, 240, 255};
        }

        CONSOLE_SCREEN_BUFFER_INFO csbi;
        int maxRows = HEIGHT;
        if (GetConsoleScreenBufferInfo(consoleHandle, &csbi)) {
            int visibleRows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
            if (visibleRows < maxRows) {
                maxRows = visibleRows;
            }
        }

        std::string out = "\033[H";
        RGB lastColor = {-1, -1, -1};
        for (int r = 0; r < maxRows; ++r) {
            for (int c = 0; c < WIDTH; ++c) {
                if (grid[r][c] != " " && colorGrid[r][c] != lastColor) {
                    out += ansiRGB(colorGrid[r][c]);
                    lastColor = colorGrid[r][c];
                }
                out += grid[r][c];
            }
            if (r + 1 < maxRows) {
                out += '\n';
            }
        }
        out += "\033[0m";

        std::cout << out << std::flush;
        Sleep(95);
        frame++;
    }

    return 0;
}