// mayhem/lsan_off.cc — build-time LeakSanitizer off-switch.
//
// packJPG's parser (read_jpeg, packjpg.cpp:2129) leaks internal buffers on its malformed-input
// error paths — a real but low-severity defect that would otherwise fire on nearly every fuzz
// input and drown out the memory-corruption / UB bugs this harness targets (OOB read/write, the
// coefficient-decode UB). ASan stays fully on; only leak detection is disabled, and only at build
// time via this linked hook (never __lsan_disable()/__lsan_enable() at runtime — unreliable, and
// Mayhem alone owns ASAN/LSan options; see spec-check.sh).
extern "C" int __lsan_is_turned_off(void) { return 1; }
