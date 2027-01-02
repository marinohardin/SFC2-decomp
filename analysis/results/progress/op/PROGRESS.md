# Progress

Written by `python3 scripts/progress.py --markdown`; do not edit by hand. Generated 2027-01-02T12:20:53Z.

Progress: 89.60% exact, 0.00% functional, 3.15% partial, 0.00% lifted, 2.58% original x86 of .text (3,751,936 bytes); named: 34.56% real symbol, 49.16% with class, of 24,677 functions. Game-only: 94.06% exact, 0.00% functional, 3.36% partial of 3,433,278 bytes; 32.68% real symbol, 47.32% with class, of 23,772 functions.

## Code

One row per ordinary function; its bytes include the EH funclets its EH tables reference (16,519 funclets, 167,842 bytes, matched through `eh_funclet_parents.tsv`). `% .text` is over the whole original `.text` (3,751,936 bytes); `% code` is over the bytes of ordinary functions and their funclets. Not classified: 527 funclets with no known parent (5,274 bytes) and 204 thunks (1,060 bytes); the rest of `.text` is data and padding.

| status | functions | bytes | of which funclets | % .text | % code | game fns | game bytes | % game code |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| exact | 24,081 | 3,361,566 | 160,085 | 89.60 | 93.99 | 23,238 | 3,229,401 | 94.06 |
| functional | 0 | 0 | 0 | 0.00 | 0.00 | 0 | 0 | 0.00 |
| partial | 158 | 118,126 | 2,594 | 3.15 | 3.30 | 154 | 115,422 | 3.36 |
| lifted | 0 | 0 | 0 | 0.00 | 0.00 | 0 | 0 | 0.00 |
| original-x86 | 438 | 96,978 | 5,163 | 2.58 | 2.71 | 380 | 88,455 | 2.58 |
| all | 24,677 | 3,576,670 | 167,842 | 95.33 | 100.00 | 23,772 | 3,433,278 | 100.00 |

## Names

One tier per function, the first that applies in this order. "Real symbol" is every tier above `rtti-class`; "with class" adds `rtti-class`.

| named by | functions | % | game fns | % game |
| --- | ---: | ---: | ---: | ---: |
| sdk-exact | 1,856 | 7.52 | 1,548 | 6.51 |
| sdk-fid | 170 | 0.69 | 144 | 0.61 |
| vs-fid | 264 | 1.07 | 83 | 0.35 |
| manual | 2 | 0.01 | 2 | 0.01 |
| sdk-fuzzy | 733 | 2.97 | 721 | 3.03 |
| string | 0 | 0.00 | 0 | 0.00 |
| claim | 5,503 | 22.30 | 5,271 | 22.17 |
| rtti-class | 3,602 | 14.60 | 3,481 | 14.64 |
| none | 12,547 | 50.84 | 12,522 | 52.68 |
| real symbol | 8,528 | 34.56 | 7,769 | 32.68 |
| with class | 12,130 | 49.16 | 11,250 | 47.32 |

Game-only leaves out the functions flagged as library code: crt 180, cryptopp 8, stl 521, wonapi 196. The flag comes from names, so unnamed library code still counts as game code.

## History

- 2026-11-03T11:43:47Z: exact 0.00%, functional 0.00%, lifted 92.52% of .text; real symbol 9.81%, with class 39.12% of 27,479 functions; game-only exact 0.00%, functional 0.00%
- 2026-11-09T00:47:08Z: exact 0.09%, functional 0.00%, lifted 92.42% of .text; real symbol 9.81%, with class 39.12% of 27,479 functions; game-only exact 0.10%, functional 0.00%
- 2026-11-10T04:47:55Z: exact 0.36%, functional 0.00%, lifted 92.16% of .text; real symbol 9.81%, with class 39.12% of 27,479 functions; game-only exact 0.41%, functional 0.00%
- 2026-11-11T12:47:02Z: exact 1.90%, functional 0.00%, lifted 90.62% of .text; real symbol 9.81%, with class 39.12% of 27,479 functions; game-only exact 2.14%, functional 0.00%
- 2026-11-16T05:01:14Z: exact 4.46%, functional 0.00%, lifted 0.00% of .text; real symbol 11.53%, with class 44.94% of 23,071 functions; game-only exact 5.02%, functional 0.00%
- 2026-11-16T18:30:47Z: exact 4.56%, functional 0.00%, partial 1.72%, lifted 0.00% of .text; real symbol 11.53%, with class 44.94% of 23,071 functions; game-only exact 5.13%, functional 0.00%, partial 1.93%
- 2026-11-17T04:19:10Z: exact 8.40%, functional 0.00%, partial 3.25%, lifted 0.00% of .text; real symbol 11.53%, with class 44.94% of 23,071 functions; game-only exact 9.46%, functional 0.00%, partial 3.66%
- 2026-11-19T02:41:04Z: exact 13.12%, functional 0.00%, partial 4.17%, lifted 0.00% of .text; real symbol 11.52%, with class 44.94% of 23,071 functions; game-only exact 14.78%, functional 0.00%, partial 4.70%
- 2026-11-19T07:05:13Z: exact 13.12%, functional 0.00%, partial 4.17%, lifted 0.00% of .text; real symbol 13.09%, with class 45.53% of 23,071 functions; game-only exact 14.78%, functional 0.00%, partial 4.70%
- 2026-11-19T07:05:37Z: exact 13.12%, functional 0.00%, partial 4.17%, lifted 0.00% of .text; real symbol 13.09%, with class 45.53% of 23,071 functions; game-only exact 14.78%, functional 0.00%, partial 4.70%
- 2026-11-20T04:54:37Z: exact 14.24%, functional 0.00%, partial 4.55%, lifted 0.00% of .text; real symbol 13.68%, with class 45.58% of 23,071 functions; game-only exact 16.04%, functional 0.00%, partial 5.13%
- 2026-11-25T20:42:09Z: exact 14.78%, functional 0.00%, partial 4.85%, lifted 0.00% of .text; real symbol 13.79%, with class 45.63% of 23,071 functions; game-only exact 16.65%, functional 0.00%, partial 5.47%
- 2026-11-26T17:37:36Z: exact 15.32%, functional 0.00%, partial 4.86%, lifted 0.00% of .text; real symbol 13.92%, with class 45.67% of 23,071 functions; game-only exact 17.25%, functional 0.00%, partial 5.47%
- 2026-11-27T12:35:58Z: exact 16.02%, functional 0.00%, partial 4.77%, lifted 0.00% of .text; real symbol 14.03%, with class 45.69% of 23,071 functions; game-only exact 18.05%, functional 0.00%, partial 5.38%
- 2026-11-28T12:55:18Z: exact 16.08%, functional 0.00%, partial 4.74%, lifted 0.00% of .text; real symbol 15.66%, with class 46.39% of 23,071 functions; game-only exact 18.12%, functional 0.00%, partial 5.34%
- 2026-11-28T19:40:36Z: exact 16.09%, functional 0.00%, partial 4.74%, lifted 0.00% of .text; real symbol 15.66%, with class 46.39% of 23,071 functions; game-only exact 18.12%, functional 0.00%, partial 5.34%
- 2026-11-28T21:08:53Z: exact 16.38%, functional 0.00%, partial 4.74%, lifted 0.00% of .text; real symbol 15.91%, with class 46.39% of 23,071 functions; game-only exact 18.45%, functional 0.00%, partial 5.34%
- 2026-11-28T22:21:53Z: exact 16.44%, functional 0.00%, partial 4.74%, lifted 0.00% of .text; real symbol 16.12%, with class 46.39% of 23,071 functions; game-only exact 18.52%, functional 0.00%, partial 5.34%
- 2026-11-30T01:29:17Z: exact 16.55%, functional 0.00%, partial 4.77%, lifted 0.00% of .text; real symbol 16.14%, with class 46.39% of 23,071 functions; game-only exact 18.64%, functional 0.00%, partial 5.37%
- 2026-11-30T12:47:17Z: exact 16.74%, functional 0.00%, partial 4.79%, lifted 0.00% of .text; real symbol 16.15%, with class 46.39% of 23,071 functions; game-only exact 18.86%, functional 0.00%, partial 5.39%
- 2026-12-01T06:35:52Z: exact 16.77%, functional 0.00%, partial 4.79%, lifted 0.00% of .text; real symbol 16.15%, with class 46.39% of 23,071 functions; game-only exact 18.88%, functional 0.00%, partial 5.39%
- 2026-12-01T11:11:55Z: exact 16.77%, functional 0.00%, partial 4.79%, lifted 0.00% of .text; real symbol 16.15%, with class 46.39% of 23,071 functions; game-only exact 18.89%, functional 0.00%, partial 5.39%
- 2026-12-01T18:11:53Z: exact 16.78%, functional 0.00%, partial 4.79%, lifted 0.00% of .text; real symbol 16.15%, with class 46.39% of 23,071 functions; game-only exact 18.89%, functional 0.00%, partial 5.39%
- 2026-12-02T10:19:41Z: exact 16.90%, functional 0.00%, partial 4.80%, lifted 0.00% of .text; real symbol 16.38%, with class 46.40% of 23,071 functions; game-only exact 19.03%, functional 0.00%, partial 5.41%
- 2026-12-02T20:10:04Z: exact 16.90%, functional 0.00%, partial 4.80%, lifted 0.00% of .text; real symbol 16.38%, with class 46.40% of 23,071 functions; game-only exact 19.04%, functional 0.00%, partial 5.41%
- 2026-12-03T17:23:06Z: exact 17.20%, functional 0.00%, partial 4.85%, lifted 0.00% of .text; real symbol 16.45%, with class 46.41% of 23,071 functions; game-only exact 19.37%, functional 0.00%, partial 5.46%
- 2026-12-03T19:07:23Z: exact 17.28%, functional 0.00%, partial 4.87%, lifted 0.00% of .text; real symbol 16.45%, with class 46.41% of 23,071 functions; game-only exact 19.46%, functional 0.00%, partial 5.49%
- 2026-12-05T00:37:02Z: exact 17.52%, functional 0.00%, partial 4.88%, lifted 0.00% of .text; real symbol 16.63%, with class 46.41% of 23,071 functions; game-only exact 19.74%, functional 0.00%, partial 5.50%
- 2026-12-05T08:29:56Z: exact 17.53%, functional 0.00%, partial 4.88%, lifted 0.00% of .text; real symbol 16.63%, with class 46.41% of 23,071 functions; game-only exact 19.74%, functional 0.00%, partial 5.50%
- 2026-12-05T10:56:12Z: exact 17.60%, functional 0.00%, partial 4.88%, lifted 0.00% of .text; real symbol 16.63%, with class 46.41% of 23,071 functions; game-only exact 19.82%, functional 0.00%, partial 5.50%
- 2026-12-06T03:25:12Z: exact 17.97%, functional 0.00%, partial 4.91%, lifted 0.00% of .text; real symbol 17.76%, with class 46.43% of 23,071 functions; game-only exact 20.24%, functional 0.00%, partial 5.53%
- 2026-12-07T01:15:54Z: exact 17.98%, functional 0.00%, partial 4.91%, lifted 0.00% of .text; real symbol 17.76%, with class 46.43% of 23,071 functions; game-only exact 20.25%, functional 0.00%, partial 5.53%
- 2026-12-08T19:13:22Z: exact 18.21%, functional 0.00%, partial 4.91%, lifted 0.00% of .text; real symbol 17.80%, with class 46.43% of 23,071 functions; game-only exact 20.51%, functional 0.00%, partial 5.53%
- 2026-12-08T22:31:41Z: exact 18.28%, functional 0.00%, partial 4.90%, lifted 0.00% of .text; real symbol 17.72%, with class 46.36% of 23,071 functions; game-only exact 20.58%, functional 0.00%, partial 5.51%
- 2026-12-09T00:49:52Z: exact 18.28%, functional 0.00%, partial 4.89%, lifted 0.00% of .text; real symbol 17.72%, with class 46.36% of 23,071 functions; game-only exact 20.59%, functional 0.00%, partial 5.51%
- 2026-12-10T10:08:27Z: exact 18.29%, functional 0.00%, partial 4.89%, lifted 0.00% of .text; real symbol 17.72%, with class 46.36% of 23,071 functions; game-only exact 20.59%, functional 0.00%, partial 5.51%
- 2026-12-10T22:59:37Z: exact 18.71%, functional 0.00%, partial 4.93%, lifted 0.00% of .text; real symbol 18.22%, with class 46.38% of 23,071 functions; game-only exact 21.07%, functional 0.00%, partial 5.55%
- 2026-12-14T04:54:01Z: exact 18.74%, functional 0.00%, partial 4.94%, lifted 0.00% of .text; real symbol 18.30%, with class 46.38% of 23,071 functions; game-only exact 21.11%, functional 0.00%, partial 5.56%
- 2026-12-14T09:34:21Z: exact 19.02%, functional 0.00%, partial 4.99%, lifted 0.00% of .text; real symbol 18.31%, with class 46.38% of 23,071 functions; game-only exact 21.42%, functional 0.00%, partial 5.62%
- 2026-12-14T18:52:22Z: exact 19.27%, functional 0.00%, partial 4.98%, lifted 0.00% of .text; real symbol 18.67%, with class 46.39% of 23,071 functions; game-only exact 21.70%, functional 0.00%, partial 5.61%
- 2026-12-15T03:02:20Z: exact 19.66%, functional 0.00%, partial 5.03%, lifted 0.00% of .text; real symbol 19.10%, with class 46.40% of 23,071 functions; game-only exact 22.14%, functional 0.00%, partial 5.66%
- 2026-12-15T13:11:24Z: exact 19.89%, functional 0.00%, partial 5.04%, lifted 0.00% of .text; real symbol 19.47%, with class 46.40% of 23,071 functions; game-only exact 22.40%, functional 0.00%, partial 5.67%
- 2026-12-15T23:51:13Z: exact 20.05%, functional 0.00%, partial 5.05%, lifted 0.00% of .text; real symbol 19.82%, with class 46.40% of 23,071 functions; game-only exact 22.58%, functional 0.00%, partial 5.69%
- 2026-12-16T16:44:35Z: exact 20.59%, functional 0.00%, partial 5.08%, lifted 0.00% of .text; real symbol 20.36%, with class 46.40% of 23,071 functions; game-only exact 23.19%, functional 0.00%, partial 5.73%
- 2026-12-17T07:51:25Z: exact 21.53%, functional 0.00%, partial 5.11%, lifted 0.00% of .text; real symbol 20.87%, with class 46.47% of 23,071 functions; game-only exact 24.25%, functional 0.00%, partial 5.75%
- 2026-12-17T19:47:43Z: exact 22.00%, functional 0.00%, partial 5.13%, lifted 0.00% of .text; real symbol 21.28%, with class 46.65% of 23,071 functions; game-only exact 24.78%, functional 0.00%, partial 5.78%
- 2026-12-18T00:01:02Z: exact 22.11%, functional 0.00%, partial 5.13%, lifted 0.00% of .text; real symbol 21.40%, with class 46.77% of 23,071 functions; game-only exact 24.90%, functional 0.00%, partial 5.78%
- 2026-12-19T01:19:14Z: exact 22.13%, functional 0.00%, partial 5.13%, lifted 0.00% of .text; real symbol 21.43%, with class 46.77% of 23,071 functions; game-only exact 24.93%, functional 0.00%, partial 5.78%
- 2026-12-19T09:22:31Z: exact 22.23%, functional 0.00%, partial 5.12%, lifted 0.00% of .text; real symbol 21.48%, with class 46.77% of 23,071 functions; game-only exact 25.03%, functional 0.00%, partial 5.77%
- 2026-12-19T19:30:47Z: exact 22.43%, functional 0.00%, partial 5.13%, lifted 0.00% of .text; real symbol 21.75%, with class 46.80% of 23,071 functions; game-only exact 25.26%, functional 0.00%, partial 5.77%
- 2026-12-21T04:24:50Z: exact 22.58%, functional 0.00%, partial 5.20%, lifted 0.00% of .text; real symbol 21.86%, with class 46.81% of 23,071 functions; game-only exact 25.42%, functional 0.00%, partial 5.86%
- 2026-12-21T18:55:27Z: exact 22.69%, functional 0.00%, partial 5.21%, lifted 0.00% of .text; real symbol 21.89%, with class 46.81% of 23,071 functions; game-only exact 25.55%, functional 0.00%, partial 5.87%
- 2026-12-23T00:03:27Z: exact 22.75%, functional 0.00%, partial 5.21%, lifted 0.00% of .text; real symbol 21.97%, with class 46.82% of 23,071 functions; game-only exact 25.62%, functional 0.00%, partial 5.87%
- 2026-12-23T06:19:45Z: exact 22.88%, functional 0.00%, partial 5.09%, lifted 0.00% of .text; real symbol 21.97%, with class 46.82% of 23,071 functions; game-only exact 25.76%, functional 0.00%, partial 5.74%
- 2026-12-23T13:32:34Z: exact 25.47%, functional 0.00%, partial 4.38%, lifted 0.00% of .text; real symbol 22.30%, with class 47.09% of 23,007 functions; game-only exact 28.69%, functional 0.00%, partial 4.94%
- 2026-12-23T13:39:09Z: exact 25.47%, functional 0.00%, partial 4.38%, lifted 0.00% of .text; real symbol 22.30%, with class 47.09% of 23,007 functions; game-only exact 28.69%, functional 0.00%, partial 4.94%
- 2026-12-23T23:50:31Z: exact 29.36%, functional 0.00%, partial 4.58%, lifted 0.00% of .text; real symbol 23.37%, with class 47.17% of 23,007 functions; game-only exact 33.06%, functional 0.00%, partial 5.16%
- 2026-12-24T00:40:24Z: exact 29.38%, functional 0.00%, partial 4.57%, lifted 0.00% of .text; real symbol 23.68%, with class 47.74% of 22,711 functions; game-only exact 33.08%, functional 0.00%, partial 5.15%
- 2026-12-24T01:34:56Z: exact 29.38%, functional 0.00%, partial 4.57%, lifted 0.00% of .text; real symbol 23.68%, with class 47.75% of 22,714 functions; game-only exact 33.08%, functional 0.00%, partial 5.15%
- 2026-12-24T09:06:58Z: exact 36.85%, functional 0.00%, partial 4.49%, lifted 0.00% of .text; real symbol 26.89%, with class 48.37% of 22,714 functions; game-only exact 41.50%, functional 0.00%, partial 5.05%
- 2026-12-25T00:39:22Z: exact 45.39%, functional 0.00%, partial 3.95%, lifted 0.00% of .text; real symbol 26.88%, with class 48.36% of 22,714 functions; game-only exact 51.12%, functional 0.00%, partial 4.44%
- 2026-12-25T00:45:54Z: exact 45.39%, functional 0.00%, partial 4.42%, lifted 0.00% of .text; real symbol 29.17%, with class 48.93% of 22,714 functions; game-only exact 51.12%, functional 0.00%, partial 4.98%
- 2026-12-25T00:55:58Z: exact 45.39%, functional 0.00%, partial 4.42%, lifted 0.00% of .text; real symbol 29.16%, with class 48.93% of 22,714 functions; game-only exact 51.11%, functional 0.00%, partial 4.98%
- 2026-12-26T07:48:12Z: exact 56.33%, functional 0.00%, partial 4.28%, lifted 0.00% of .text; real symbol 31.07%, with class 49.42% of 22,714 functions; game-only exact 63.38%, functional 0.00%, partial 4.82%
- 2026-12-27T12:45:03Z: exact 64.30%, functional 0.00%, partial 6.25%, lifted 0.00% of .text; real symbol 32.22%, with class 49.73% of 22,714 functions; game-only exact 72.34%, functional 0.00%, partial 7.04%
- 2026-12-28T05:25:28Z: exact 65.05%, functional 0.00%, partial 5.50%, lifted 0.00% of .text; real symbol 32.22%, with class 49.73% of 22,714 functions; game-only exact 73.19%, functional 0.00%, partial 6.19%
- 2026-12-29T01:04:02Z: exact 73.35%, functional 0.00%, partial 5.78%, lifted 0.00% of .text; real symbol 32.55%, with class 49.78% of 22,714 functions; game-only exact 82.50%, functional 0.00%, partial 6.51%
- 2026-12-29T11:30:26Z: exact 75.93%, functional 0.00%, partial 4.49%, lifted 0.00% of .text; real symbol 32.65%, with class 49.78% of 22,714 functions; game-only exact 85.41%, functional 0.00%, partial 5.06%
- 2026-12-29T20:56:23Z: exact 76.53%, functional 0.00%, partial 4.49%, lifted 0.00% of .text; real symbol 32.90%, with class 50.03% of 22,714 functions; game-only exact 86.08%, functional 0.00%, partial 5.06%
- 2026-12-30T00:12:14Z: exact 76.82%, functional 0.00%, partial 4.76%, lifted 0.00% of .text; real symbol 33.04%, with class 50.16% of 22,714 functions; game-only exact 86.40%, functional 0.00%, partial 5.36%
- 2026-12-30T02:02:38Z: exact 76.84%, functional 0.00%, partial 4.77%, lifted 0.00% of .text; real symbol 33.07%, with class 50.19% of 22,714 functions; game-only exact 86.43%, functional 0.00%, partial 5.38%
- 2026-12-30T03:01:50Z: exact 76.84%, functional 0.00%, partial 4.77%, lifted 0.00% of .text; real symbol 33.07%, with class 50.19% of 22,714 functions; game-only exact 86.43%, functional 0.00%, partial 5.38%
- 2026-12-30T23:07:15Z: exact 80.94%, functional 0.00%, partial 3.49%, lifted 0.00% of .text; real symbol 34.29%, with class 51.80% of 22,068 functions; game-only exact 90.62%, functional 0.00%, partial 3.92%
- 2026-12-31T02:52:28Z: exact 81.55%, functional 0.00%, partial 3.35%, lifted 0.00% of .text; real symbol 34.63%, with class 52.16% of 22,032 functions; game-only exact 91.21%, functional 0.00%, partial 3.75%
- 2026-12-31T04:12:55Z: exact 81.65%, functional 0.00%, partial 3.38%, lifted 0.00% of .text; real symbol 31.10%, with class 46.76% of 24,677 functions; game-only exact 89.03%, functional 0.00%, partial 3.69%
- 2027-01-01T03:07:07Z: exact 87.40%, functional 0.00%, partial 3.20%, lifted 0.00% of .text; real symbol 32.71%, with class 47.59% of 24,677 functions; game-only exact 91.71%, functional 0.00%, partial 3.40%
- 2027-01-01T03:45:42Z: exact 87.40%, functional 0.00%, partial 3.20%, lifted 0.00% of .text; real symbol 32.71%, with class 47.59% of 24,677 functions; game-only exact 91.71%, functional 0.00%, partial 3.40%
- 2027-01-01T07:35:30Z: exact 87.48%, functional 0.00%, partial 3.13%, lifted 0.00% of .text; real symbol 32.70%, with class 47.57% of 24,677 functions; game-only exact 91.77%, functional 0.00%, partial 3.34%
- 2027-01-02T12:20:53Z: exact 89.60%, functional 0.00%, partial 3.15%, lifted 0.00% of .text; real symbol 34.56%, with class 49.16% of 24,677 functions; game-only exact 94.06%, functional 0.00%, partial 3.36%
