#pragma once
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
std::vector<std::string> wrapText(U8G2_FOR_ADAFRUIT_GFX& u8g2, const std::string& text, uint16_t maxPixelWidth) {
  std::vector<std::string> lines;
  std::istringstream words(text);
  std::string word;
  std::string currentLine;

  while (words >> word) {
    std::string candidate = currentLine.empty() ? word : currentLine + " " + word;

    if (u8g2.getUTF8Width(candidate.c_str()) <= maxPixelWidth) {
      currentLine = candidate;
    } else {
      if (!currentLine.empty()) {
        lines.push_back(currentLine);
      }

      // If a single word is wider than the card, hard-break it safely by UTF-8 codepoint
      if (u8g2.getUTF8Width(word.c_str()) > maxPixelWidth) {
        std::string chunk;
        for (size_t i = 0; i < word.size(); ) {
          // Determine byte length of the current UTF-8 character (1 to 4 bytes)
          size_t charLen = 1;
          uint8_t lead = static_cast<uint8_t>(word[i]);
          if ((lead & 0xE0) == 0xC0) charLen = 2;
          else if ((lead & 0xF0) == 0xE0) charLen = 3;
          else if ((lead & 0xF8) == 0xF0) charLen = 4;

          std::string utf8Char = word.substr(i, charLen);
          std::string nextChunk = chunk + utf8Char;

          if (u8g2.getUTF8Width(nextChunk.c_str()) > maxPixelWidth && !chunk.empty()) {
            lines.push_back(chunk);
            chunk = utf8Char;
          } else {
            chunk = nextChunk;
          }
          i += charLen;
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

String trimRight(String line, String suffix) {
  while (line.endsWith(suffix)) {
    line.remove(line.length() - 1);
  }
  return line;
}