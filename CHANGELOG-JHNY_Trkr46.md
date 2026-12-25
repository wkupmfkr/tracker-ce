# JHNY Trkr46 · Tracker+

**Unofficial community firmware for Tracker+ only** · Based on [Tracker CE v1.1.1](https://github.com/polyend/tracker-ce/releases/tag/v1.1.1) · [한국어 안내](#한국어)

**Coming from [Trkr32](https://github.com/wkupmfkr/tracker-ce/releases/tag/JHNY_Trkr32)? Download [TrackerPlus_JHNY_Trkr46_SD.zip](https://github.com/wkupmfkr/tracker-ce/releases/download/JHNY_Trkr46/TrackerPlus_JHNY_Trkr46_SD.zip).** You can go straight to Trkr46. Skip the intermediate builds. The SD bundle includes the firmware, nine synth plugins, 17 Sample Editor effects and the CE system files. Tracker Mini and the original Tracker require different firmware.

## Install

1. Back up the card, including Projects, Workspace, settings and custom files. Keep a known-good firmware and try a copy of an existing project first.
2. Extract the SD ZIP on your computer. Merge `Firmware/` and `System/` into the card root. Preserve your own files and back up same-named customizations before replacing them. The new paths include `/System/Synths/` and `/System/Effects/`. The six Trkr32 effects are included. Avoid nesting `System/System/`.
3. If you already have the complete Trkr36–45 System files, you only need [TrackerPlus_JHNY_Trkr46.ptf](https://github.com/wkupmfkr/tracker-ce/releases/download/JHNY_Trkr46/TrackerPlus_JHNY_Trkr46.ptf) in `/Firmware/`.
4. Choose **Config → Firmware → Update Firmware** and select `TrackerPlus_JHNY_Trkr46.ptf`. Keep power connected until the update finishes.

## Changes since Trkr32

### Sampling and wavetable instruments

- **Import zoom and beat grids** · Turn the jog wheel with Zoom selected. The maximum follows sample length, beyond the previous ×64 limit on long files. **Shift + Zoom** toggles the project-tempo grid in Import, Sample Playback and Sample Editor. The grid is a visual guide. Zooming no longer leaves an empty progress box on screen.
- **Save instrument and Build kit** · In Sample Loader → More, save one instrument as a `.pti`, or select a range with **Shift + ↑/↓** and build a Beat Slice kit from up to 48 occupied slots. The kit joins the selected audio ranges in slot order, without rendering each instrument’s FX.
- **WT Cycle** · Analyze extracts cycles. Single resamples one selected cycle to 32–2,048 samples. Single C3 converts a full single-cycle sample to 512 samples and sets up a tuned forward loop. Failed conversions now explain why. The waveform view shows the full end of short samples.
- **Auto C3 and Loop Crossfade** · In Sample Playback, **Shift + Preview** tunes a RAM loop as one cycle, keeping the original sample length. For ordinary forward/backward RAM loops, **Shift + wheel** adjusts the crossfade and **Shift + Delete** resets it. Crossfade needs audio beyond the loop boundary and is unavailable with Auto C3, ping-pong or streaming.
- **WT Builder and Morph** · Stop playback and recording, then use **Shift + Play Mode** in Sample Playback. Pick 2–47 single-cycle slots in order and press Build. A new wavetable goes into the first free slot. Originals stay intact. **Linear** blends adjacent waves and **Step** switches discretely. Existing instruments default to Step. New builds default to Linear. WT Env/LFO curves now show start, end and factory/user source.

### Pattern and performance

- **Pattern editing** · Choose a four-track default or an eight-track overview in Config → General → Pattern view. Tap Pattern to toggle temporarily. Track wrap is optional. Set Project Settings → Transpose → In scale for scale-aware edits.
- **Instrument assignment** · In Pattern Rec, hold Instrument, pick an instrument and release to update a cell or selection, including empty cells. Notes, FX, velocity and Micro Move stay intact. OFF/CUT/FAD are skipped. **Instrument + Delete** clears notes and instrument numbers together, including leftover synth/MIDI assignments.
- **Song Loop & Queue** · In the Song pattern list, extend a selection with **Shift + ↓**, then use **Shift + Play**. During Song playback, enable Rec to move the cursor independently. `Q>` means queued and `LP` means looping. Continue Song releases the loop. Song Repeat counts still apply.
- **X tempo multiplier** · Uppercase X in either FX slot applies ×⅛, ¼, ½, 1, 2, 4 or 8 to the whole pattern, combined with individual track rates. Use X 1 to restore normal speed. Lowercase x remains Break pattern.
- **Perform** · Scenes recall combinations of pads. MIDI CC A–F follows the last MIDI instrument played on each track. Direct CC sends to a fixed channel and controller per column, even before any note. In Rec, select Direct, turn the wheel for the CC number and use **Shift + wheel** for channel.
- **Two pad settings** · Under Config → General, **Pads preview** selects Off, Track or Pattern. The next item, **Playback pads**, selects Playhead or Playing Notes. Playhead follows each track’s step. Playing Notes follows sequencer note and chord events until release, including gates. Stopped preview still follows the cursor. Try **Pattern + Playing Notes** for the whole arrangement.

### MIDI Mixer and compatibility

- **Master 3/4** now controls MIDI tracks 9–16. Hold a track key and turn the wheel to scale the velocity of future MIDI and internal synth notes. Hold the key and tap Delete to reset to 127. Tap to mute or use Shift + tap for multi-solo. The meters show velocity. Already sounding notes retain their level.
- **CC33–40** control tracks 9–16 respectively. Save the project to recall its eight faders. Older songs start at 127. A setting of 0 keeps positive note velocities at a minimum of 1, so use Mute for silence. Set Max tracks to 16 to expose all eight strips.
- The CE update brings the unified System layout, PHZ and OXIDE, MIDI Program Change pattern switching, project track limits and WAV import/export in Sample Editor. The existing **C3 = MIDI 60** convention remains. Legacy sample tuning is preserved. Keep originals before re-saving projects on older firmware, which may discard newer settings.

### Fixes and checks

Fixed a playback stall after loading some existing projects, an out-of-bounds Config initialization and descending Roll calculations. Trkr46 reduces redundant pad and MIDI fader redraws. The pad comparison matched Trkr45 in 12,000 simulated cases. With guides off and 16 simultaneous triads, note-map lookups per redraw fell from 2,304 to 48. This measures display work only.

All 96 static initializers completed in ARM emulation. Project round trips, CC routing, Roll, track rates and Song transitions passed targeted tests. Installation and Playing Notes were confirmed on a Tracker+. Full hardware, SD, audio and external MIDI coverage remains open.

---

## 한국어

**Tracker+ 전용 비공식 커뮤니티 펌웨어**입니다. CE 1.1.1 기반이며 오리지널 Tracker와 Tracker Mini에는 설치할 수 없습니다.

**Trkr32에서 바로 올릴 때는 [전체 SD ZIP](https://github.com/wkupmfkr/tracker-ce/releases/download/JHNY_Trkr46/TrackerPlus_JHNY_Trkr46_SD.zip)을 받으세요.** 중간 버전은 건너뛰어도 됩니다. 펌웨어와 신스 플러그인 9종, 샘플 에디터 효과 17종, CE 시스템 파일이 들어 있습니다.

### 설치

1. 프로젝트, Workspace, 설정과 사용자 파일을 포함해 SD 카드를 백업하고 정상 작동하던 펌웨어를 보관하세요. 기존 곡은 복사본으로 먼저 확인하세요.
2. ZIP을 컴퓨터에서 풀고 `Firmware/`와 `System/` 폴더를 SD 카드 최상위에 합치세요. 사용자 파일을 보존하고 이름이 같은 파일은 교체 전에 백업하세요. 신스와 효과의 새 경로는 `/System/Synths/`와 `/System/Effects/`입니다. Trkr32에서 추가한 효과 6종도 포함됩니다. `System/System/`으로 중첩되지 않게 주의하세요.
3. Trkr36–45의 전체 System 파일이 이미 있으면 [펌웨어 파일](https://github.com/wkupmfkr/tracker-ce/releases/download/JHNY_Trkr46/TrackerPlus_JHNY_Trkr46.ptf)만 `/Firmware/`에 넣으면 됩니다.
4. **Config → Firmware → Update Firmware**에서 `TrackerPlus_JHNY_Trkr46.ptf`를 선택하세요. 완료될 때까지 전원을 유지하세요.

### Trkr32 이후 달라진 샘플 편집과 웨이브테이블

- **Import 확대와 비트 그리드** · Zoom을 선택하고 휠을 돌리면 샘플 길이에 맞춰 확대됩니다. 긴 파일에서는 기존 ×64 한도보다 더 확대할 수 있습니다. Import, Sample Playback, Sample Editor에서 **Shift + Zoom**으로 프로젝트 BPM 기준선을 켜고 끕니다. 확대 후 빈 진행창이 남던 문제도 수정했습니다.
- **악기 저장과 키트 제작** · Sample Loader → More에서 악기 하나를 `.pti`로 저장합니다. **Shift + ↑/↓**로 범위를 선택하고 Build kit를 누르면 빈 슬롯을 건너뛰고 최대 48개 샘플을 Beat Slice 키트로 만듭니다. 각 악기의 선택 구간을 슬롯 순서대로 붙이며 악기별 FX는 렌더링하지 않습니다.
- **WT Cycle** · Analyze는 주기를 분석하고 Single은 선택한 한 주기를 32–2,048샘플로 변환합니다. Single C3는 샘플 전체가 한 주기인 파형을 512샘플로 변환하고 정방향 루프의 음정을 맞춥니다. 적용할 수 없는 이유를 표시하며 짧은 파형 끝이 잘려 보이던 문제도 고쳤습니다.
- **Auto C3와 Loop Crossfade** · RAM 루프에서 **Shift + Preview**로 원본 길이를 유지한 채 한 주기 기준으로 조율합니다. 일반 정·역방향 RAM 루프는 **Shift + 휠**로 크로스페이드를 조절하고 **Shift + Delete**로 초기화합니다. 루프 경계 바깥에 여유 파형이 필요하며 Auto C3, 핑퐁, 스트리밍에서는 적용되지 않습니다.
- **WT Builder와 Morph** · 재생과 녹음을 멈추고 Sample Playback에서 **Shift + Play Mode**를 누르세요. 싱글 사이클 슬롯 2–47개를 원하는 순서대로 선택하고 Build를 누르면 첫 빈 슬롯에 새 웨이브테이블이 만들어집니다. 원본은 유지됩니다. Linear는 인접 파형 사이를 보간하며 Step은 파형을 한 칸씩 전환합니다. 기존 악기는 Step, 새로 빌드한 악기는 Linear가 기본입니다. WT Env/LFO 그래프에는 시작점과 끝점, 팩토리·사용자 곡선 출처가 표시됩니다.

### 패턴과 라이브 퍼포먼스

- **패턴 편집** · Config → General → Pattern view에서 기본 4트랙 또는 8트랙 보기를 선택합니다. Pattern을 짧게 누르면 임시 전환됩니다. Track wrap으로 양 끝 트랙을 연결할 수 있습니다. Project Settings → Transpose → In scale은 선택한 스케일을 따라 이조합니다.
- **악기 변경** · Pattern Rec에서 Instrument를 누른 채 악기를 고르고 떼면 현재 셀이나 선택 영역의 악기 번호가 바뀝니다. 빈 셀에도 입력되며 노트, FX, 벨로시티와 Micro Move는 유지됩니다. OFF/CUT/FAD는 건너뜁니다. **Instrument + Delete**로 노트와 악기 번호를 함께 지우거나 남아 있는 신스·MIDI 악기 번호를 지울 수 있습니다.
- **Song Loop & Queue** · Song 오른쪽 목록에서 **Shift + ↓**로 구간을 늘리고 **Shift + Play**를 누릅니다. 송 재생 중에는 Rec를 켜면 커서를 따로 움직일 수 있습니다. `Q>`는 예약, `LP`는 반복입니다. Continue Song으로 해제하며 기존 Song Repeat 횟수도 반영됩니다.
- **X 배속 FX** · FX1 또는 FX2의 대문자 X는 패턴 전체 속도를 ⅛, ¼, ½, 1, 2, 4, 8배로 바꿉니다. 트랙별 속도와 곱해지며 X 1로 복귀합니다. 소문자 x는 기존 Break pattern입니다.
- **Perform** · 씬으로 여러 패드 조합을 한 번에 불러옵니다. MIDI CC A–F는 각 트랙에서 마지막으로 연주한 MIDI 악기의 할당을 따릅니다. Direct CC는 노트가 없어도 각 열에서 지정한 채널과 CC로 보냅니다. Rec에서 Direct를 선택하고 휠로 CC 번호, **Shift + 휠**로 채널을 설정합니다.
- **패드 설정 두 가지** · Config → General → **Pads preview**는 Off, Track, Pattern 중 표시 범위를 고릅니다. 바로 아래 **Playback pads**에서 Playhead는 트랙별 재생 위치를, Playing Notes는 게이트 종료를 포함한 시퀀서의 노트·코드 시작과 종료를 따라갑니다. 정지 중에는 기존처럼 커서를 따릅니다. 전체 트랙의 연주를 보려면 **Pattern + Playing Notes**를 선택하세요.

### MIDI 믹서와 호환성

- **Master 3/4**에 9–16번 트랙용 믹서가 추가됐습니다. 트랙 버튼을 누른 채 휠로 다음 MIDI·내장 신스 노트의 벨로시티를 조절합니다. 버튼을 누른 채 Delete로 127에 복귀합니다. 짧게 누르면 뮤트, Shift와 함께 누르면 다중 솔로입니다. 미터는 벨로시티를 표시하며 이미 울리는 음의 레벨은 유지됩니다.
- **CC33–40**은 순서대로 9–16번 트랙에 대응합니다. 프로젝트를 저장하면 페이더 8개 값도 저장됩니다. 이전 곡은 127로 시작합니다. 페이더가 0이어도 양수 벨로시티는 최소 1로 전송되므로 완전한 무음에는 Mute를 사용하세요. Max tracks를 16으로 설정하면 8개 모두 표시됩니다.
- CE 업데이트로 System 폴더 통합, PHZ와 OXIDE, MIDI Program Change 패턴 전환, 프로젝트 트랙 수 설정, Sample Editor의 WAV 불러오기와 내보내기가 들어왔습니다. 기존 **C3 = MIDI 60** 기준과 구형 샘플 악기의 튜닝은 유지됩니다. 이전 펌웨어에서 다시 저장하면 새 설정이 사라질 수 있으니 원본을 보관하세요.

### 안정화와 확인 범위

기존 곡을 연 뒤 재생이 멈추던 문제, Config 초기화 중 배열 범위를 벗어나던 쓰기, 하강 Roll 계산을 수정했습니다. Trkr46은 패드와 MIDI 페이더의 중복 갱신을 줄였습니다. PC에서 Trkr45와 비교한 패드 표시 12,000건이 모두 일치했습니다. 가이드를 끄고 16트랙에 각각 3화음을 표시할 때 갱신당 음정 조회는 2,304회에서 48회로 줄었습니다. 화면 표시 연산을 측정한 수치입니다.

ARM 모의 환경에서 정적 초기화 96개가 모두 완료됐으며 프로젝트 저장·복원, CC 라우팅, Roll, 트랙 배속과 송 전환을 검사했습니다. Tracker+ 실기에서 설치와 Playing Notes 동작을 확인했습니다. 모든 실기 환경의 SD 카드, 오디오, 외부 MIDI 동작을 검증한 것은 아닙니다.

## Source & credits / 소스와 기여

- [Trkr46 source / 전체 소스](https://github.com/wkupmfkr/tracker-ce/tree/JHNY_Trkr46) · [Cumulative patch / 누적 패치](https://github.com/wkupmfkr/tracker-ce/releases/download/JHNY_Trkr46/JHNY_Trkr46.patch) against [Polyend CE v1.1.1](https://github.com/polyend/tracker-ce/tree/767e39f73b905e32057edefe1365110691dc9e0a).
- Thanks to [P-N-E-M / PNEMv4](https://github.com/P-N-E-M/pnem-tracker-ce/tree/PNEMv4) for the original work on in-scale transpose, track navigation, WT Cycle, instrument and kit export, Perform scenes and MIDI CC, Song Loop & Queue and X tempo. These features were adapted for Trkr.
- [License](https://github.com/wkupmfkr/tracker-ce/blob/JHNY_Trkr46/LICENSE) · [Third-party notices](https://github.com/wkupmfkr/tracker-ce/blob/JHNY_Trkr46/NOTICE.md) · [Factory synth terms](https://github.com/wkupmfkr/tracker-ce/blob/JHNY_Trkr46/synth/prebuilt/LICENSE-PROPRIETARY.txt)
- [SHA-256 checksums](https://github.com/wkupmfkr/tracker-ce/releases/download/JHNY_Trkr46/SHA256SUMS.txt) · [Validation details](https://github.com/wkupmfkr/tracker-ce/releases/download/JHNY_Trkr46/validation.json)
