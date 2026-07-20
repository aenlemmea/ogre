> [!IMPORTANT]  
> Proper benchmarks are due. These are simple timings (redirected to `/dev/null`) done on a test setup with no warmup/control.


## `1gb_fake_log.txt` Creation

```bash
yes "2026-07-20 10:00:00 [INFO] System is running smoothly without any business office issues." | head -c 1G > test/1gb_fake_log.txt
```

```bash
echo ">>> UNIQUE_END_MARKER_2026: The business office is now closed! <<<" >> test/1gb_fake_log.txt
```


## Timing Results

**Target File:** `test/1gb_fake_log.txt`
**File Size:** `1.1 GB`
**Pattern:** `UNIQUE_END_MARKER_2026`

---

### 1. `mmap` + streamed output (no output string creation)

| Tool | Real | User | Sys |
|------|-----:|-----:|----:|
| `grep` | **0.257s** | 0.149s | 0.108s |
| `ogre` | **0.115s** | 0.060s | 0.048s |

**Result:** `ogre` is approximately **2.2× faster** than `grep`.

---

### 2. `mmap` + output buffered (no streaming) + `string_view` constructed without size

| Tool | Real | User | Sys |
|------|-----:|-----:|----:|
| `grep` | **0.642s** | 0.195s | 0.389s |
| `ogre` | **1.271s** | 0.269s | 0.993s |

**Result:** `grep` is approximately **2× faster** than `ogre`.

---

### 3. No `mmap` (`ifstream` + `istreambuf_iterator`) + buffered output

| Tool | Real | User | Sys |
|------|-----:|-----:|----:|
| `grep` | **0.655s** | 0.145s | 0.457s |
| `ogre` | **37.421s** | 35.914s | 1.473s |

**Result:** `grep` is approximately **57× faster** than `ogre`.

---