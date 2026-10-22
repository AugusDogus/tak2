// Tak 2 launcher (the one-click app's first window): Play / Continue / Level Select, display / graphics / audio / controls / saves settings,
// kept in ~/Library/Application Support/Tak2 Port: settings.json = the current settings (every change; presets change only these), my_settings.json =
// the player's own saved settings, written ONLY by the "Save my settings" button and loaded at every launch when it exists (no test, preset or
// rewrap writes it). TAK2_SETTINGS=FILE (tools/port/app_test.py) makes FILE the current-settings file and skips my_settings.json. It only passes options to the game binary (Resources/tak2) that the verified
// build already supports; options that need runtime work are shown disabled with "coming soon".
// Build: tools/port/make_app.sh (swiftc -parse-as-library). Modes: no arguments = the launcher window; game arguments (e.g. --frames) = start the
// game at once with the saved settings plus those arguments and quit with it (tools/port/app_test.py); --snapshot DIR = render every launcher
// page to DIR/*.png offscreen (build/port/launcher_shots) and exit.
import SwiftUI
import AppKit
import Carbon.HIToolbox

// MARK: - paths and settings

enum Paths {
    static let resources = Bundle.main.resourceURL!
    // TAK2_SUPPORT_DIR: another folder for checks of the launcher itself (never the player's)
    static let support = ProcessInfo.processInfo.environment["TAK2_SUPPORT_DIR"].flatMap { $0.isEmpty ? nil : URL(fileURLWithPath: $0) }
        ?? FileManager.default.homeDirectoryForCurrentUser.appendingPathComponent("Library/Application Support/Tak2 Port")
    static var card: URL { support.appendingPathComponent("card") }
    static var states: URL { support.appendingPathComponent("states") }
    static var settings: URL { support.appendingPathComponent("settings.json") }
    static var mySettings: URL { support.appendingPathComponent("my_settings.json") }   // the player's own: only the "Save my settings" button writes it
    static var testSettings: URL? { ProcessInfo.processInfo.environment["TAK2_SETTINGS"].flatMap { $0.isEmpty ? nil : URL(fileURLWithPath: $0) } }
    // session recordings: TAK2_RECORDINGS_DIR when set, else the app's own folder
    static var recs: URL {
        ProcessInfo.processInfo.environment["TAK2_RECORDINGS_DIR"].flatMap { $0.isEmpty ? nil : URL(fileURLWithPath: $0) }
            ?? support.appendingPathComponent("recordings")
    }
    static func art(_ name: String) -> NSImage? { NSImage(contentsOf: resources.appendingPathComponent("art/" + name)) }
}

struct Settings: Codable, Equatable {
    var preset = "enhanced"          // "original" | "enhanced" | "custom"
    var windowSize = "960x720"
    var internalRes = 0              // 0 = window resolution, 1..4 = N x 640x480
    var msaa = 4                     // 1, 2, 4, 8
    var aniso = 16                   // 0, 4, 16
    var lastLevel = ""
    var record: Bool? = nil          // "Record my session" (on unless switched off)
    var lighting: String? = nil      // "original" | "pixel": the game's lighting evaluated per vertex (original) or per pixel (enhanced); nil = per-pixel
    var specular: Bool? = nil        // optional highlights with per-pixel lighting (off unless switched on)
    var lightingPixel: Bool { (lighting ?? "pixel") == "pixel" }
    // the enhanced Look post-process (game --look): each effect on/off + strength 0..1; nil = the Enhanced defaults
    var aspect: String? = nil        // "4:3" (original) | "16:9" (game --aspect 16:9: Hor+ wider view, HUD and menus stay a centred 4:3 block)
    var fps60: Bool? = nil           // "Frame rate: 60 (smooth)": in-between pictures with the camera interpolated (game logic stays at 30 Hz); off unless switched on
    var ssaoOn: Bool? = nil, ssao: Double? = nil, bloomOn: Bool? = nil, bloom: Double? = nil
    var gradeOn: Bool? = nil, grade: Double? = nil, gradeMode: String? = nil, sharpenOn: Bool? = nil, sharpen: Double? = nil
    var lookArg: String? {
        var p: [String] = []
        if ssaoOn ?? true { p.append(String(format: "ssao=%.2f", ssao ?? 0.6)) }
        if bloomOn ?? true { p.append(String(format: "bloom=%.2f", bloom ?? 0.4)) }
        if gradeOn ?? true { p.append(String(format: "grade=%@:%.2f", gradeMode ?? "natural", grade ?? 0.6)) }
        if sharpenOn ?? true { p.append(String(format: "sharpen=%.2f", sharpen ?? 0.3)) }
        return p.isEmpty ? nil : p.joined(separator: ",")
    }
    var recordOn: Bool { record ?? false }
    var native: Bool? = nil          // Advanced > "Use rewritten (native) functions": the game with --overrides (on unless switched off); off = the whole-game AOT only. Presets leave it alone
    var nativeOn: Bool { native ?? true }
    static var defaults: Settings { var d = Settings(); d.apply(preset: "enhanced"); return d }
    static func read(_ u: URL) -> Settings? { try? JSONDecoder().decode(Settings.self, from: Data(contentsOf: u)) }
    // at launch: a test's own file (TAK2_SETTINGS), else the player's saved settings, else the last current settings, else Enhanced
    static func load() -> Settings {
        if let t = Paths.testSettings { return read(t) ?? defaults }
        return mine() ?? read(Paths.settings) ?? defaults
    }
    static func mine() -> Settings? { read(Paths.mySettings) }
    static func mineDate() -> Date? { (try? FileManager.default.attributesOfItem(atPath: Paths.mySettings.path))?[.modificationDate] as? Date }
    private func write(to u: URL) -> Bool {
        try? FileManager.default.createDirectory(at: u.deletingLastPathComponent(), withIntermediateDirectories: true)
        let e = JSONEncoder(); e.outputFormatting = [.prettyPrinted, .sortedKeys]
        guard let d = try? e.encode(self) else { return false }
        return (try? d.write(to: u, options: .atomic)) != nil
    }
    func save() { _ = write(to: Paths.testSettings ?? Paths.settings) }   // the current settings, on every change
    func saveMine() -> Bool { write(to: Paths.mySettings) }               // the "Save my settings" button, nothing else
    // the same settings (the last Level Select pick is not a setting)
    func sameSettings(_ o: Settings) -> Bool { var a = self, b = o; a.lastLevel = ""; b.lastLevel = ""; return a == b }
    mutating func apply(preset p: String) {
        preset = p
        if p == "original" { internalRes = 1; msaa = 1; aniso = 0; lighting = "original"; specular = false; fps60 = false; aspect = "4:3"; ssaoOn = false; bloomOn = false; gradeOn = false; sharpenOn = false }
        if p == "enhanced" { internalRes = 0; msaa = 4; aniso = 16; lighting = "pixel"; fps60 = true; ssaoOn = true; bloomOn = true; gradeOn = true; sharpenOn = true }
    }
    // the game's own options for these settings
    var gameArgs: [String] {
        var a = ["--msaa", String(msaa), "--aniso", String(aniso)]
        if internalRes > 0 { a += ["--scale", String(internalRes)] }
        if lightingPixel { a += ["--lighting", "pixel"] + (specular == true ? ["--specular"] : []) }
        if let l = lookArg { a += ["--look", l] }
        if fps60 == true { a += ["--fps60"] }
        if aspect == "16:9" { a += ["--aspect", "16:9"] }
        return a
    }
}

// MARK: - levels and save slots

struct Level: Identifiable { let id: String; let name: String; let world: String }
let levels: [Level] = [
    Level(id: "PLNTRM1A", name: "Pupununu Village (A)", world: "Village"), Level(id: "PLNTRM1B", name: "Pupununu Village (B)", world: "Village"),
    Level(id: "ST1D1", name: "Dream World 1-1", world: "Dream World"), Level(id: "ST1D2", name: "Dream World 1-2", world: "Dream World"),
    Level(id: "ST1D3", name: "Dream World 1-3", world: "Dream World"), Level(id: "ST1N2", name: "Nightmare 1-2", world: "Nightmare"),
    Level(id: "ST1N3", name: "Nightmare 1-3", world: "Nightmare"), Level(id: "ST1N4", name: "Nightmare 1-4", world: "Nightmare"),
    Level(id: "ST1RR1", name: "Rescue Run 1-1", world: "Rescue Run"), Level(id: "ST1RR2", name: "Rescue Run 1-2", world: "Rescue Run"),
    Level(id: "ST2MJINT", name: "Moonjuju Interior", world: "Stage 2"), Level(id: "ST2RAA", name: "Stage 2 RA-A", world: "Stage 2"),
    Level(id: "ST2RAB", name: "Stage 2 RA-B", world: "Stage 2"), Level(id: "ST2RR3", name: "Rescue Run 2-3", world: "Stage 2"),
    Level(id: "ST2RWA", name: "Stage 2 RW-A", world: "Stage 2"), Level(id: "ST2RWB", name: "Stage 2 RW-B", world: "Stage 2"),
    Level(id: "ST2RWC", name: "Stage 2 RW-C", world: "Stage 2"), Level(id: "DRMFORT", name: "Dream Fortress", world: "Finale"),
    Level(id: "DRMTWR", name: "Dream Tower", world: "Finale"), Level(id: "FINAL", name: "Final Level", world: "Finale"),
]

struct Slot: Identifiable { let id: Int; let url: URL; let date: Date }
func saveSlots() -> [Slot] {
    (1...8).compactMap { n in
        let u = Paths.states.appendingPathComponent("slot\(n).t2s")
        guard let a = try? FileManager.default.attributesOfItem(atPath: u.path), let d = a[.modificationDate] as? Date else { return nil }
        return Slot(id: n, url: u, date: d)
    }
}

// MARK: - game process

final class Game: ObservableObject {
    @Published var running = false
    @Published var lastMarker = ""
    var proc: Process?
    var recPath: URL?
    var markers: String?
    var startedAt = Date()
    var logPath: URL { Paths.support.appendingPathComponent("last_run.log") }
    // Cmd+M while the game runs: a timestamped marker next to the recording (seconds since start, the game frame from its log, wall time)
    func marker() {
        guard running, let m = markers else { return }
        var frame = "?"
        if let h = try? FileHandle(forReadingFrom: logPath) {
            let size = h.seekToEndOfFile(); h.seek(toFileOffset: size > 65536 ? size - 65536 : 0)
            let tail = String(decoding: h.readDataToEndOfFile(), as: UTF8.self)
            // the LAST frame line (a .backwards option is ignored for regular-expression searches)
            if let re = try? NSRegularExpression(pattern: #"\[gate\] f(\d+) "#), let m = re.matches(in: tail, range: NSRange(tail.startIndex..., in: tail)).last,
               let r = Range(m.range(at: 1), in: tail) { frame = String(tail[r]) }
        }
        let line = String(format: "%.2f\t%@\t%@\n", Date().timeIntervalSince(startedAt), frame, ISO8601DateFormatter().string(from: Date()))
        if let h = FileHandle(forWritingAtPath: m) { h.seekToEndOfFile(); h.write(line.data(using: .utf8)!); try? h.close() }
        lastMarker = "f\(frame)"; NSSound(named: "Tink")?.play()
    }
    var exitAfter = false
    func start(_ s: Settings, extra: [String] = [], loadState: URL? = nil) {
        guard !running else { return }
        try? FileManager.default.createDirectory(at: Paths.card, withIntermediateDirectories: true)
        try? FileManager.default.createDirectory(at: Paths.states, withIntermediateDirectories: true)
        let p = Process()
        let r = Paths.resources
        p.executableURL = r.appendingPathComponent("tak2")
        p.currentDirectoryURL = r
        var args = ["--dol", r.appendingPathComponent("game/main.dol").path, "--env", r.appendingPathComponent("env").path,
                    "--iso", r.appendingPathComponent("game/game.iso").path, "--window", "--fmv", "--card", "--card-dir", Paths.card.path]
        if FileManager.default.fileExists(atPath: r.appendingPathComponent("runtime/overrides_enabled.txt").path),
           ((try? String(contentsOf: r.appendingPathComponent("runtime/overrides_enabled.txt"))) ?? "").count > 0, s.nativeOn { args.append("--overrides") }
        args += s.gameArgs
        if let st = loadState { args += ["--load-state", st.path] }
        recPath = nil
        if s.recordOn {
            try? FileManager.default.createDirectory(at: Paths.recs, withIntermediateDirectories: true)
            let f = DateFormatter(); f.dateFormat = "yyyy-MM-dd_HH-mm-ss"
            let base = Paths.recs.appendingPathComponent("tak2_" + f.string(from: Date()))
            recPath = base.appendingPathExtension("t2rec")
            args += ["--record", recPath!.path]
            let meta: [String: Any] = ["started": ISO8601DateFormatter().string(from: Date()), "start_state": loadState?.path ?? "", "settings": ["msaa": s.msaa, "aniso": s.aniso, "internalRes": s.internalRes, "windowSize": s.windowSize, "native": s.nativeOn],
                                       "game_args": args + extra, "markers_file": base.path + ".markers.tsv", "note": "T2REC2 input recording; replay with: tak2 ... --replay FILE (plus --load-state START_STATE when set)"]
            if let d = try? JSONSerialization.data(withJSONObject: meta, options: [.prettyPrinted, .sortedKeys]) { try? d.write(to: base.appendingPathExtension("json")) }
            markers = base.path + ".markers.tsv"
            try? "seconds_since_start\tframe\twall_time\n".write(toFile: markers!, atomically: true, encoding: .utf8)
        }
        args += extra
        p.arguments = args
        var env = ProcessInfo.processInfo.environment
        env["TAK2_STATE_DIR"] = Paths.states.path
        env["TAK2_APP_MENU"] = Paths.support.path
        env["TAK2_FFMPEG"] = r.appendingPathComponent("ffmpeg").path
        env["TAK2_ENABLED_LIST"] = r.appendingPathComponent("runtime/overrides_enabled.txt").path
        env["TAK2_WINDOW_SIZE"] = s.windowSize
        if s.aspect == "16:9", let x = s.windowSize.firstIndex(of: "x"), let h = Int(s.windowSize[s.windowSize.index(after: x)...]) { env["TAK2_WINDOW_SIZE"] = "\(h * 16 / 9)x\(h)" }   // the same height, 16:9 wide
        if s.recordOn { env["TAK2_GATELOG"] = "1" }   // per-frame log lines: the markers carry the game frame
        p.environment = env
        let log = Paths.support.appendingPathComponent("last_run.log")
        if !FileManager.default.fileExists(atPath: log.path) { FileManager.default.createFile(atPath: log.path, contents: nil) }
        if let h = try? FileHandle(forWritingTo: log) { h.seekToEndOfFile(); p.standardOutput = h; p.standardError = h }   // appended: one log across runs
        p.terminationHandler = { [weak self] _ in
            DispatchQueue.main.async {
                Hotkey.unregister()
                self?.running = false
                if self?.exitAfter == true { NSApp.terminate(nil) }
                NSApp.windows.first?.makeKeyAndOrderFront(nil); NSApp.activate(ignoringOtherApps: true)
            }
        }
        do { try p.run(); proc = p; running = true; startedAt = Date(); NSApp.windows.first?.orderOut(nil); if s.recordOn { Hotkey.register { [weak self] in self?.marker() } } } catch { running = false }
    }
}

enum Hotkey {
    static var ref: EventHotKeyRef?
    static var handler: (() -> Void)?
    static var installed = false
    static func register(_ h: @escaping () -> Void) {
        handler = h
        if !installed {
            var spec = EventTypeSpec(eventClass: OSType(kEventClassKeyboard), eventKind: UInt32(kEventHotKeyPressed))
            InstallEventHandler(GetApplicationEventTarget(), { _, _, _ in DispatchQueue.main.async { Hotkey.handler?() }; return noErr }, 1, &spec, nil, nil)
            installed = true
        }
        if ref == nil {
            let st = RegisterEventHotKey(UInt32(kVK_ANSI_M), UInt32(cmdKey), EventHotKeyID(signature: OSType(0x54414B32), id: 1), GetApplicationEventTarget(), 0, &ref)
            try? "RegisterEventHotKey Cmd+M status \(st) \(Date())\n".write(to: Paths.support.appendingPathComponent("hotkey_status"), atomically: true, encoding: .utf8)
        }
    }
    static func unregister() { if let r = ref { UnregisterEventHotKey(r); ref = nil } }
}

// MARK: - views

let winW: CGFloat = 1040, winH: CGFloat = 700
let gold = Color(red: 1.0, green: 0.78, blue: 0.25)
let panel = Color.black.opacity(0.55)

struct Background: View {
    var body: some View {
        ZStack {
            if let bg = Paths.art("background.jpg") { Image(nsImage: bg).resizable().aspectRatio(contentMode: .fill).frame(width: winW, height: winH).clipped() } else { Color(red: 0.1, green: 0.12, blue: 0.2) }
            LinearGradient(colors: [.black.opacity(0.35), .black.opacity(0.8)], startPoint: .top, endPoint: .bottom)
        }.frame(width: winW, height: winH).clipped()
    }
}

struct BigButton: View {
    let title: String; let subtitle: String; var enabled = true; let action: () -> Void
    var body: some View {
        Button(action: action) {
            VStack(spacing: 2) {
                Text(title).font(.system(size: 26, weight: .heavy, design: .rounded))
                Text(subtitle).font(.system(size: 11)).opacity(0.8)
            }.frame(width: 230, height: 64).foregroundColor(.black)
            .background(RoundedRectangle(cornerRadius: 14).fill(enabled ? gold : Color.gray))
        }.buttonStyle(.plain).disabled(!enabled)
    }
}

struct Section_<C: View>: View {
    let title: String; @ViewBuilder let content: C
    var body: some View {
        VStack(alignment: .leading, spacing: 10) {
            Text(title).font(.system(size: 15, weight: .bold, design: .rounded)).foregroundColor(gold)
            content
        }.padding(14).frame(maxWidth: .infinity, alignment: .leading).background(RoundedRectangle(cornerRadius: 12).fill(panel))
    }
}

struct Seg<T: Hashable>: View {
    let label: String; let options: [(String, T)]; @Binding var value: T; var labelWidth: CGFloat = 150
    var body: some View {
        HStack(spacing: 10) {
            if !label.isEmpty { Text(label).frame(width: labelWidth, alignment: .leading) }
            HStack(spacing: 4) {
                ForEach(options.indices, id: \.self) { i in
                    let o = options[i]
                    Button { value = o.1 } label: {
                        Text(o.0).font(.system(size: 12, weight: value == o.1 ? .bold : .regular)).padding(.horizontal, 12).padding(.vertical, 5)
                            .background(RoundedRectangle(cornerRadius: 7).fill(value == o.1 ? gold : Color.white.opacity(0.12)))
                            .foregroundColor(value == o.1 ? .black : .white)
                    }.buttonStyle(.plain)
                }
            }
            Spacer()
        }
    }
}

struct Strength: View {   // a slider drawn in SwiftUI (AppKit's Slider does not render in the --snapshot pages), 0.1 ... 1.0
    @Binding var value: Double
    var body: some View {
        GeometryReader { g in
            let w = g.size.width, f = CGFloat((value - 0.1) / 0.9)
            ZStack(alignment: .leading) {
                Capsule().fill(Color.white.opacity(0.15)).frame(height: 6)
                Capsule().fill(Color(red: 1, green: 0.79, blue: 0.24)).frame(width: max(6, f * w), height: 6)
                Circle().fill(Color.white).frame(width: 16, height: 16).offset(x: f * (w - 16))
            }
            .frame(height: g.size.height).contentShape(Rectangle())
            .gesture(DragGesture(minimumDistance: 0).onChanged { v in value = min(1.0, max(0.1, 0.1 + 0.9 * Double(v.location.x / max(w, 1)))) })
        }
    }
}
struct LookRow: View {   // on/off + strength slider
    let label: String; @Binding var on: Bool; @Binding var value: Double
    var body: some View {
        HStack(spacing: 10) {
            Text(label).frame(width: 150, alignment: .leading)
            Seg(label: "", options: [("Off", false), ("On", true)], value: $on).frame(width: 130)
            Strength(value: $value).frame(width: 220, height: 22).disabled(!on).opacity(on ? 1 : 0.4)
            Text(String(format: "%.0f%%", value * 100)).font(.caption).frame(width: 44, alignment: .trailing).opacity(on ? 1 : 0.4)
            Spacer()
        }
    }
}
struct Soon: View { let text: String; var body: some View { HStack { Text(text); Spacer(); Text("coming soon").font(.caption).padding(.horizontal, 6).padding(.vertical, 2).background(Capsule().fill(Color.white.opacity(0.15))) }.foregroundColor(.white.opacity(0.45)) } }

enum Page: String, CaseIterable { case home = "Play", levels = "Level Select", display = "Display", graphics = "Graphics", audio = "Audio", controls = "Controls", saves = "Saves", advanced = "Advanced" }

struct LauncherView: View {
    @State var s = Settings.load()
    @State var page: Page = .home
    @State var mine: Settings? = Settings.mine()      // my_settings.json as last read or saved
    @State var mineDate: Date? = Settings.mineDate()
    @ObservedObject var game: Game
    var body: some View {
        ZStack {
            Background()
            VStack(spacing: 0) {
                HStack(alignment: .center) {
                    if let logo = Paths.art("logo.png") {   // optional artwork: Resources/art/logo.png
                         Image(nsImage: logo).resizable().aspectRatio(contentMode: .fit).frame(height: 110).shadow(radius: 8) }
                    Spacer()
                    VStack(alignment: .trailing, spacing: 4) {
                        Text("GameCube port").font(.caption).foregroundColor(.white.opacity(0.7))
                        Text(buildInfo()).font(.system(size: 10, design: .monospaced)).foregroundColor(.white.opacity(0.5))
                    }
                }.padding(.horizontal, 24).padding(.top, 14)
                HStack(spacing: 6) {
                    ForEach(Page.allCases, id: \.self) { p in
                        Button(p.rawValue) { page = p }.buttonStyle(.plain)
                            .font(.system(size: 13, weight: page == p ? .bold : .regular, design: .rounded))
                            .padding(.horizontal, 12).padding(.vertical, 6)
                            .background(Capsule().fill(page == p ? gold : Color.black.opacity(0.4)))
                            .foregroundColor(page == p ? .black : .white)
                    }
                }.padding(.vertical, 10)
                if page == .home || page == .display || page == .graphics || page == .advanced { settingsBar.padding(.horizontal, 24).padding(.bottom, 10) }
                Group {
                    switch page {
                    case .home: home
                    case .levels: levelSelect
                    case .display: display
                    case .graphics: graphics
                    case .audio: audio
                    case .controls: controls
                    case .saves: saves
                    case .advanced: advanced
                    }
                }.padding(.horizontal, 24).padding(.bottom, 20).frame(maxHeight: .infinity, alignment: .top)
            }
        }
        .frame(width: winW, height: winH).clipped()
        .onChange(of: s) { _ in s.save() }
    }

    // Save my settings / Restore my saved settings: the only writer of my_settings.json
    var settingsBar: some View {
        HStack(spacing: 10) {
            Button { if s.saveMine() { mine = Settings.mine(); mineDate = Settings.mineDate() } } label: {
                Text("Save my settings").font(.system(size: 12, weight: .bold)).padding(.horizontal, 12).padding(.vertical, 5).background(Capsule().fill(gold)).foregroundColor(.black)
            }.buttonStyle(.plain)
            Button { if let m = Settings.mine() { s = m; mine = m; mineDate = Settings.mineDate() } } label: {
                Text("Restore my saved settings").font(.system(size: 12, weight: .semibold)).padding(.horizontal, 12).padding(.vertical, 5).background(Capsule().fill(Color.white.opacity(0.15))).foregroundColor(.white)
            }.buttonStyle(.plain).disabled(mine == nil).opacity(mine == nil ? 0.4 : 1)
            if let d = mineDate, mine != nil {
                Text("Saved ✓ " + d.formatted(date: Calendar.current.isDateInToday(d) ? .omitted : .abbreviated, time: .shortened)).font(.system(size: 12, weight: .semibold)).foregroundColor(Color(red: 0.55, green: 0.9, blue: 0.55))
            } else {
                Text("No saved settings yet").font(.system(size: 12)).foregroundColor(.white.opacity(0.6))
            }
            if let m = mine, !s.sameSettings(m) {
                Text("Unsaved changes").font(.caption).padding(.horizontal, 8).padding(.vertical, 2).background(Capsule().fill(Color.orange.opacity(0.85))).foregroundColor(.black)
            }
            Spacer()
        }
    }

    func buildInfo() -> String { let b = (try? String(contentsOf: Paths.resources.appendingPathComponent("BUILD.txt"))) ?? ""; let g = b.split(separator: "\n").first(where: { $0.hasPrefix("game: ") }).map { String($0.dropFirst(6)) } ?? ""; let n = ((try? String(contentsOf: Paths.resources.appendingPathComponent("runtime/overrides_enabled.txt"))) ?? "").split(separator: "\n").count
        return s.nativeOn && n > 0 ? "\(g)  ·  \(n) native functions  ·  whole-game AOT" : "\(g)  ·  native functions off  ·  whole-game AOT only" }

    var home: some View {
        HStack(alignment: .center, spacing: 28) {
            if let box = Paths.art("box.png") { Image(nsImage: box).resizable().aspectRatio(contentMode: .fit).frame(height: 360).shadow(color: .black, radius: 14) }
            VStack(alignment: .leading, spacing: 14) {
                BigButton(title: "PLAY", subtitle: "start the game") { game.start(s) }
                let last = saveSlots().max(by: { $0.date < $1.date })
                BigButton(title: "CONTINUE", subtitle: last.map { "slot \($0.id) - " + $0.date.formatted(date: .abbreviated, time: .shortened) } ?? "no save state yet", enabled: last != nil) {
                    if let l = last { game.start(s, loadState: l.url) }
                }
                BigButton(title: "LEVEL SELECT", subtitle: "jump into any of the 20 levels") { page = .levels }
                Button { s.record = !s.recordOn } label: {
                    HStack(spacing: 10) {
                        ZStack(alignment: s.recordOn ? .trailing : .leading) {
                            Capsule().fill(s.recordOn ? gold : Color.white.opacity(0.25)).frame(width: 40, height: 22)
                            Circle().fill(Color.white).frame(width: 18, height: 18).padding(2)
                        }
                        VStack(alignment: .leading, spacing: 1) {
                            Text("Record my session").font(.system(size: 13, weight: .semibold)).foregroundColor(.white)
                            Text(s.recordOn ? "inputs saved to \(Paths.recs.path.replacingOccurrences(of: FileManager.default.homeDirectoryForCurrentUser.path, with: "~")); Cmd+M in game drops a marker" : "off").font(.caption2).foregroundColor(.white.opacity(0.7))
                        }
                    }
                }.buttonStyle(.plain).padding(.top, 4)
                Text("Preset: \(s.preset.capitalized)  ·  \(s.internalRes == 0 ? "window resolution" : "\(s.internalRes)x internal")  ·  MSAA \(s.msaa)x  ·  aniso \(s.aniso)x  ·  \(s.lightingPixel ? "per-pixel lighting" : "original lighting")")
                    .font(.caption).foregroundColor(.white.opacity(0.8)).padding(.top, 6)
                Text("In game: F5 / Cmd+S save state, F8 / Cmd+L load, Cmd+1..8 slot, F9 / Cmd+G original vs enhanced picture, Ctrl+Cmd+F fullscreen")
                    .font(.caption2).foregroundColor(.white.opacity(0.6)).frame(width: 420, alignment: .leading)
            }
            Spacer()
        }.padding(.top, 10)
    }

    var levelSelect: some View {
        VStack(spacing: 6) {
            ForEach(0..<4, id: \.self) { row in
                HStack(spacing: 10) {
                    ForEach(levels[(row * 5)..<(row * 5 + 5)]) { l in levelTile(l) }
                }
            }
            Text(FileManager.default.fileExists(atPath: Paths.resources.appendingPathComponent("states").path)
                 ? "Each level starts from a save state taken right after the level loads."
                 : "No level states in this build: run tools/port/make_states.sh, then build the app again.")
                .font(.caption2).foregroundColor(.white.opacity(0.6))
        }
    }
    func levelTile(_ l: Level) -> some View {
        let st = Paths.resources.appendingPathComponent("states/L_\(l.id).t2state")
        return Button { s.lastLevel = l.id; game.start(s, loadState: st) } label: {
            VStack(spacing: 3) {
                if let img = Paths.art("levels/\(l.id).png") { Image(nsImage: img).resizable().aspectRatio(contentMode: .fill).frame(width: 176, height: 88).clipped().cornerRadius(6) }
                else { Rectangle().fill(Color.gray.opacity(0.4)).frame(width: 176, height: 88).cornerRadius(6) }
                Text(l.name).font(.system(size: 12, weight: .semibold)).foregroundColor(.white).lineLimit(1)
                Text(l.id).font(.system(size: 9, design: .monospaced)).foregroundColor(.white.opacity(0.6))
            }.padding(5).frame(width: 188).background(RoundedRectangle(cornerRadius: 9).fill(s.lastLevel == l.id ? gold.opacity(0.35) : panel))
        }.buttonStyle(.plain).disabled(!FileManager.default.fileExists(atPath: st.path)).opacity(FileManager.default.fileExists(atPath: st.path) ? 1 : 0.45)
    }

    var display: some View {
        VStack(spacing: 12) {
            Section_(title: "Window") {
                Seg(label: "Window size", options: ["640x480", "960x720", "1280x960", "1600x1200", "1920x1440"].map { ($0, $0) }, value: $s.windowSize)
                Soon(text: "Start in fullscreen (in game: Ctrl+Cmd+F or Game menu > Toggle Fullscreen)")
                Soon(text: "Borderless window")
                Soon(text: "V-sync off (the game runs v-synced)")
            }
            Section_(title: "Internal resolution") {
                Seg(label: "Internal resolution", options: [("Window", 0), ("Native 640x480", 1), ("2x", 2), ("3x", 3), ("4x", 4)], value: Binding(get: { s.internalRes }, set: { s.internalRes = $0; s.preset = "custom" }))
                Text("Window = the window's full pixel resolution (the enhanced default).").font(.caption).foregroundColor(.white.opacity(0.7))
            }
        }.foregroundColor(.white)
    }

    var graphics: some View {
        Group { if CommandLine.arguments.contains("--snapshot") { graphicsBody } else { ScrollView(.vertical, showsIndicators: true) { graphicsBody } } }   // ScrollView (AppKit) does not render in snapshots
    }
    var graphicsBody: some View {
        VStack(spacing: 12) {
            Section_(title: "Preset") {
                Seg(label: "Preset", options: [("Original", "original"), ("Enhanced", "enhanced"), ("Custom", "custom")], value: Binding(get: { s.preset }, set: { s.apply(preset: $0) }))
                Text("Original = the console's 640x480 frame, no anti-aliasing, the game's own texture filtering and per-vertex lighting. In game, F9 / Cmd+G flips between original and enhanced.")
                    .font(.caption).foregroundColor(.white.opacity(0.7))
            }
            Section_(title: "Quality") {
                Seg(label: "Anti-aliasing", options: [("Off", 1), ("2x", 2), ("4x", 4), ("8x", 8)], value: Binding(get: { s.msaa }, set: { s.msaa = $0; s.preset = "custom" }))
                Seg(label: "Texture filtering", options: [("Game", 0), ("4x", 4), ("16x", 16)], value: Binding(get: { s.aniso }, set: { s.aniso = $0; s.preset = "custom" }))
                Seg(label: "Lighting", options: [("Original (per vertex)", "original"), ("Per-pixel", "pixel")], value: Binding(get: { s.lightingPixel ? "pixel" : "original" }, set: { s.lighting = $0; s.preset = "custom" }))
                Seg(label: "Specular highlights", options: [("Off", false), ("On", true)], value: Binding(get: { s.specular == true }, set: { s.specular = $0; s.preset = "custom" }))
                    .disabled(!s.lightingPixel).opacity(s.lightingPixel ? 1 : 0.45)
                Text("Per-pixel: the same lights, colours and materials the game sets, evaluated per pixel on lit characters and objects (the levels themselves are pre-lit). Original turns it off; so does F9 / Cmd+G in game.")
                    .font(.caption).foregroundColor(.white.opacity(0.7))
                Seg(label: "Aspect ratio", options: [("4:3 (original)", "4:3"), ("16:9 (wider view)", "16:9")], value: Binding(get: { s.aspect ?? "4:3" }, set: { s.aspect = $0; s.preset = "custom" }))
                Seg(label: "Frame rate", options: [("30 (original)", false), ("60 (smooth)", true)], value: Binding(get: { s.fps60 == true }, set: { s.fps60 = $0; s.preset = "custom" }))
                Text("60: an extra picture between every two game frames: camera, objects, character poses and smoothly moving effects halfway; particle effects whose slots are reused stay at 30. Game speed is unchanged.")
                    .font(.caption).foregroundColor(.white.opacity(0.7))
            }
            Section_(title: "Look (enhanced)") {
                LookRow(label: "Ambient occlusion", on: Binding(get: { s.ssaoOn ?? true }, set: { s.ssaoOn = $0; s.preset = "custom" }), value: Binding(get: { s.ssao ?? 0.6 }, set: { s.ssao = $0; s.preset = "custom" }))
                LookRow(label: "Bloom", on: Binding(get: { s.bloomOn ?? true }, set: { s.bloomOn = $0; s.preset = "custom" }), value: Binding(get: { s.bloom ?? 0.4 }, set: { s.bloom = $0; s.preset = "custom" }))
                LookRow(label: "Colour grading", on: Binding(get: { s.gradeOn ?? true }, set: { s.gradeOn = $0; s.preset = "custom" }), value: Binding(get: { s.grade ?? 0.6 }, set: { s.grade = $0; s.preset = "custom" }))
                Seg(label: "Grading style", options: [("Natural", "natural"), ("Vivid", "vivid"), ("Warm", "warm")], value: Binding(get: { s.gradeMode ?? "natural" }, set: { s.gradeMode = $0; s.preset = "custom" }))
                    .disabled(!(s.gradeOn ?? true)).opacity((s.gradeOn ?? true) ? 1 : 0.45)
                LookRow(label: "Sharpening", on: Binding(get: { s.sharpenOn ?? true }, set: { s.sharpenOn = $0; s.preset = "custom" }), value: Binding(get: { s.sharpen ?? 0.3 }, set: { s.sharpen = $0; s.preset = "custom" }))
                Text("Applied to the 3D scene only: HUD, menus, text and movies stay as the game draws them. In game: pause menu (Esc) > Settings, or F9 / Cmd+G for the original picture.")
                    .font(.caption).foregroundColor(.white.opacity(0.7))
            }
        }.foregroundColor(.white)
    }

    var advanced: some View {
        VStack(spacing: 12) {
            Section_(title: "Game code") {
                Seg(label: "Use rewritten (native) functions", options: [("On", true), ("Off", false)], value: Binding(get: { s.nativeOn }, set: { s.native = $0 }), labelWidth: 240)
                Text("On: the game functions rewritten from the decompiled source run natively (the build info line shows how many). Off: the whole game runs as translated GameCube code only (the AOT), without them. Takes effect at the next start.")
                    .font(.caption).foregroundColor(.white.opacity(0.7))
            }
        }.foregroundColor(.white)
    }

    var audio: some View {
        Section_(title: "Audio") {
            Text("The game mixes music, effects and voices itself; the port plays its output at full volume. Use the Mac's volume for now.")
                .font(.caption).foregroundColor(.white.opacity(0.75))
            Soon(text: "Master volume")
            Soon(text: "Music / effects / voice volume (if the game's mixer separates them)")
        }.foregroundColor(.white)
    }

    let padMap: [(String, String, String)] = [("Move", "Left stick", "W A S D"), ("Camera", "Right stick", "I J K L"), ("D-pad", "D-pad", "Arrow keys"),
        ("A (jump)", "Cross", "Return"), ("B (attack)", "Circle", "Backspace"), ("X", "Square", "X"), ("Y", "Triangle", "C"),
        ("Z", "R1", "V"), ("L / R", "L2 / R2", "Q / E"), ("Start / pause", "Options", "Space"),
        ("Save state", "Create + R1", "F5 or Cmd+S"), ("Load state", "Create + L1", "F8 or Cmd+L"), ("State slot", "Create + D-pad left/right", "Cmd+1..8, F6 / F7")]
    var controls: some View {
        Section_(title: "Controls") {
            Grid(alignment: .leading, horizontalSpacing: 24, verticalSpacing: 5) {
                GridRow { Text("Action").bold(); Text("Controller").bold(); Text("Keyboard").bold() }
                ForEach(padMap, id: \.0) { r in GridRow { Text(r.0); Text(r.1).foregroundColor(.white.opacity(0.85)); Text(r.2).foregroundColor(.white.opacity(0.85)) } }
            }.font(.system(size: 12))
            Soon(text: "Remap buttons")
            Soon(text: "Stick deadzone")
        }.foregroundColor(.white)
    }

    var saves: some View {
        VStack(spacing: 12) {
            Section_(title: "Save states") {
                let slots = saveSlots()
                if slots.isEmpty { Text("No save states yet: press F5 or Cmd+S in game.").foregroundColor(.white.opacity(0.75)) }
                ForEach(slots) { sl in
                    HStack {
                        Text("Slot \(sl.id)").bold(); Text(sl.date.formatted(date: .abbreviated, time: .shortened)).foregroundColor(.white.opacity(0.8))
                        Spacer()
                        Button { game.start(s, loadState: sl.url) } label: { Text("Load").bold().padding(.horizontal, 12).padding(.vertical, 4).background(Capsule().fill(gold)).foregroundColor(.black) }.buttonStyle(.plain)
                    }
                }
                Soon(text: "Slot screenshots")
            }
            Section_(title: "Folders") {
                Text("Memory card and save states: \(Paths.support.path)").font(.caption).foregroundColor(.white.opacity(0.75))
                Button { try? FileManager.default.createDirectory(at: Paths.states, withIntermediateDirectories: true); NSWorkspace.shared.open(Paths.support) } label: { Text("Open saves folder").bold().padding(.horizontal, 14).padding(.vertical, 6).background(Capsule().fill(gold)).foregroundColor(.black) }.buttonStyle(.plain)
            }
        }.foregroundColor(.white)
    }
}

// MARK: - app

var currentGame: Game?
final class AppDelegate: NSObject, NSApplicationDelegate {
    func applicationShouldTerminateAfterLastWindowClosed(_ sender: NSApplication) -> Bool { !(currentGame?.running ?? false) }
    // Quit while the game runs: SIGINT to the game (SDL turns it into a normal quit event, the game shuts down cleanly), wait up to 10 s
    func applicationShouldTerminate(_ sender: NSApplication) -> NSApplication.TerminateReply {
        guard let g = currentGame, g.running, let p = g.proc, p.isRunning else { return .terminateNow }
        p.interrupt()
        DispatchQueue.global().async {
            let t0 = Date(); while p.isRunning && Date().timeIntervalSince(t0) < 10 { usleep(100_000) }
            if p.isRunning { p.terminate() }
            DispatchQueue.main.async { NSApp.reply(toApplicationShouldTerminate: true) }
        }
        return .terminateLater
    }
}

@main
struct TakLauncherApp: App {
    @NSApplicationDelegateAdaptor(AppDelegate.self) var delegate
    @StateObject var game = Game()
    init() {
        let a = Array(CommandLine.arguments.dropFirst())
        if let i = a.firstIndex(of: "--snapshot"), i + 1 < a.count { Snapshot.run(to: a[i + 1]); exit(0) }
    }
    var body: some Scene {
        WindowGroup("Tak 2") {
            LauncherView(game: game).onAppear {
                currentGame = game
                DistributedNotificationCenter.default().addObserver(forName: Notification.Name("io.github.tak2port.marker"), object: nil, queue: .main) { _ in game.marker() }   // same as Cmd+M (tools/port/app_test.py)
                try? FileManager.default.createDirectory(at: Paths.support, withIntermediateDirectories: true)
                try? "\(Date())".write(to: Paths.support.appendingPathComponent("launcher_ready"), atomically: true, encoding: .utf8)   // tools/port/app_test.py: the window came up
                let a = Array(CommandLine.arguments.dropFirst()).filter { !$0.hasPrefix("-psn_") }
                if !a.isEmpty { game.exitAfter = true; game.start(Settings.load(), extra: a) }   // pass-through: tests / scripted runs
            }
        }.windowResizability(.contentSize)
    }
}

@MainActor enum Snapshot {
    static func run(to dir: String) {
        try? FileManager.default.createDirectory(atPath: dir, withIntermediateDirectories: true)
        for p in Page.allCases {
            let v = LauncherView(page: p, game: Game())
            let r = ImageRenderer(content: v); r.scale = 1
            if let img = r.nsImage, let tiff = img.tiffRepresentation, let rep = NSBitmapImageRep(data: tiff), let png = rep.representation(using: .png, properties: [:]) {
                try? png.write(to: URL(fileURLWithPath: dir).appendingPathComponent("launcher_\(String(describing: p)).png"))
            }
        }
    }
}
