#include <sstream>
#include <string>
#include <vector>
#include <GxEPD2_BW.h>

std::vector<std::string> splitLines(const std::string& text) {
  std::vector<std::string> lines;
  std::istringstream stream(text);
  std::string line;

  while (std::getline(stream, line)) {
    // Strip Windows '\r' if present
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    // Optional: skip completely blank lines
    if (!line.empty()) {
      lines.push_back(line);
    }
  }
  return lines;
}

// Vibe coded, im too lazy for this logic
std::vector<std::string> wrapText(Adafruit_GFX& gfx, const std::string& text, uint16_t maxPixelWidth) {
  std::vector<std::string> lines;
  std::istringstream words(text);
  std::string word;
  std::string currentLine;

  int16_t x1, y1;
  uint16_t tw, th;

  while (words >> word) {
    std::string candidate = currentLine.empty() ? word : currentLine + " " + word;
    gfx.getTextBounds(candidate.c_str(), 0, 0, &x1, &y1, &tw, &th);

    if (tw <= maxPixelWidth) {
      currentLine = candidate;
    } else {
      if (!currentLine.empty()) {
        lines.push_back(currentLine);
      }
      // If a single word is wider than the card, hard-break it character by character
      gfx.getTextBounds(word.c_str(), 0, 0, &x1, &y1, &tw, &th);
      if (tw > maxPixelWidth) {
        std::string chunk;
        for (char c : word) {
          std::string nextChunk = chunk + c;
          gfx.getTextBounds(nextChunk.c_str(), 0, 0, &x1, &y1, &tw, &th);
          if (tw > maxPixelWidth && !chunk.empty()) {
            lines.push_back(chunk);
            chunk = std::string(1, c);
          } else {
            chunk = nextChunk;
          }
        }
        currentLine = chunk;
      } else {
        currentLine = word;
      }
    }
  }

  if (!currentLine.empty()) {
    lines.push_back(currentLine);
  }
  return lines;
}