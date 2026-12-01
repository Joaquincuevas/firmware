// Pins layoutTelemetryEntries() in src/modules/Telemetry/TelemetryEntryLayout.h, which places the readings on the
// BaseUI Air Quality and Environment frames. Required: no two strings on a row may overlap, and readings keep
// their order. Regression guarded (#12569): the frames always put the first reading right-aligned on the header
// line and every later pair in two fixed half-screen columns, so a long label ("PM2.5: 1234ug/m3") ran into the
// header text or into the right column. Widths are pixel counts as getStringWidth() returns them.
#include "modules/Telemetry/TelemetryEntryLayout.h"
#include <Arduino.h>
#include <unity.h>

void setUp(void) {}
void tearDown(void) {}

static const int SCREEN = 128;
static const int GAP = 3;

// Short entries keep the existing layout: first one on the header line, the rest in pairs.
void test_short_entries_keep_header_slot_and_pairs()
{
    std::vector<TelemetryEntryRow> rows = layoutTelemetryEntries({40, 40, 40, 40, 40}, 40, SCREEN, GAP);
    TEST_ASSERT_EQUAL_INT(3, (int)rows.size());
    TEST_ASSERT_EQUAL_INT(0, rows[0].right);
    TEST_ASSERT_EQUAL_INT(1, rows[1].left);
    TEST_ASSERT_EQUAL_INT(2, rows[1].right);
    TEST_ASSERT_EQUAL_INT(3, rows[2].left);
    TEST_ASSERT_EQUAL_INT(4, rows[2].right);
}

// A first entry that would collide with the sender label moves off the header line.
void test_first_entry_too_wide_for_header_line_moves_down()
{
    std::vector<TelemetryEntryRow> rows = layoutTelemetryEntries({70}, 60, SCREEN, GAP);
    TEST_ASSERT_EQUAL_INT(2, (int)rows.size());
    TEST_ASSERT_EQUAL_INT(-1, rows[0].right);
    TEST_ASSERT_EQUAL_INT(0, rows[1].left);
    TEST_ASSERT_EQUAL_INT(-1, rows[1].right);
}

// A left entry wider than its half gets a row to itself instead of running into the right column.
void test_wide_left_entry_takes_whole_row()
{
    std::vector<TelemetryEntryRow> rows = layoutTelemetryEntries({30, 80, 40}, 40, SCREEN, GAP);
    TEST_ASSERT_EQUAL_INT(3, (int)rows.size());
    TEST_ASSERT_EQUAL_INT(1, rows[1].left);
    TEST_ASSERT_EQUAL_INT(-1, rows[1].right);
    TEST_ASSERT_EQUAL_INT(2, rows[2].left);
}

// A right entry wider than its half would be clipped at the screen edge, so it starts its own row.
void test_wide_right_entry_starts_own_row()
{
    std::vector<TelemetryEntryRow> rows = layoutTelemetryEntries({30, 40, 70}, 40, SCREEN, GAP);
    TEST_ASSERT_EQUAL_INT(3, (int)rows.size());
    TEST_ASSERT_EQUAL_INT(1, rows[1].left);
    TEST_ASSERT_EQUAL_INT(-1, rows[1].right);
    TEST_ASSERT_EQUAL_INT(2, rows[2].left);
}

// Exactly filling the left half plus the gap still pairs; one pixel more does not.
void test_left_column_boundary_is_inclusive()
{
    TEST_ASSERT_EQUAL_INT(2, layoutTelemetryEntries({10, 61, 40}, 40, SCREEN, GAP)[1].right);
    TEST_ASSERT_EQUAL_INT(-1, layoutTelemetryEntries({10, 62, 40}, 40, SCREEN, GAP)[1].right);
}

// No entries still yields the header row, so the caller draws the sender line.
void test_no_entries_yields_header_only()
{
    std::vector<TelemetryEntryRow> rows = layoutTelemetryEntries({}, 40, SCREEN, GAP);
    TEST_ASSERT_EQUAL_INT(1, (int)rows.size());
    TEST_ASSERT_EQUAL_INT(-1, rows[0].right);
}

void setup()
{
    UNITY_BEGIN();
    RUN_TEST(test_short_entries_keep_header_slot_and_pairs);
    RUN_TEST(test_first_entry_too_wide_for_header_line_moves_down);
    RUN_TEST(test_wide_left_entry_takes_whole_row);
    RUN_TEST(test_wide_right_entry_starts_own_row);
    RUN_TEST(test_left_column_boundary_is_inclusive);
    RUN_TEST(test_no_entries_yields_header_only);
    exit(UNITY_END());
}

void loop() {}
