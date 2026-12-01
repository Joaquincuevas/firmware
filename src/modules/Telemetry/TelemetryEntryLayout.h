#pragma once

#include <cstddef>
#include <vector>

// One screen row of a telemetry frame: indices into the entry list, -1 for an empty slot.
// Row 0 is the header line; its left side is the sender label, so only `right` is used there.
struct TelemetryEntryRow {
    int left;
    int right;
};

// Places entries (by pixel width) on rows without letting any two overlap: the first entry goes right-aligned on
// the header line only if it clears the header label, and later entries pair up in two columns only when each
// fits its half of the screen; anything wider gets a row to itself.
inline std::vector<TelemetryEntryRow> layoutTelemetryEntries(const std::vector<int> &widths, int headerWidth, int screenWidth,
                                                             int gap)
{
    std::vector<TelemetryEntryRow> rows;
    const int n = (int)widths.size();
    const int rightColumnX = screenWidth / 2;
    int i = 0;

    TelemetryEntryRow header = {-1, -1};
    if (n > 0 && headerWidth + gap + widths[0] <= screenWidth)
        header.right = i++;
    rows.push_back(header);

    while (i < n) {
        if (i + 1 < n && widths[i] + gap <= rightColumnX && rightColumnX + widths[i + 1] <= screenWidth) {
            rows.push_back({i, i + 1});
            i += 2;
        } else {
            rows.push_back({i, -1});
            i += 1;
        }
    }
    return rows;
}
