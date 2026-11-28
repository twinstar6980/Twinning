import AppKit
import UserNotifications
import FlutterMacOS

class PlatformIntegrationManager: NSObject, UNUserNotificationCenterDelegate {

  // MARK: - variable

  private var channel: FlutterMethodChannel!

  private var window: NSWindow!

  // MARK: - construct

  private override init(
  ) {
    self.channel = nil
    self.window = nil
    return
  }

  // MARK: - singleton

  public static func instance(
  ) -> PlatformIntegrationManager {
    struct Holder {
      static let instance = PlatformIntegrationManager()
    }
    return Holder.instance
  }

  // MARK: - inject

  public func inject_AppDelegate_applicationWillFinishLaunching(
    _ host: AppDelegate,
    _ with_notification: Notification,
  ) -> Void {
    return try! self.executePlatformTask(
      nil,
      {
        NSAppleEventManager.shared().setEventHandler(
          self,
          andSelector: #selector(self.resolveAppleEventForUrl(_:withReplyEvent:)),
          forEventClass: AEEventClass(kInternetEventClass),
          andEventID: AEEventID(kAEGetURL),
        )
        return
      },
    )
  }

  public func inject_MainFlutterWindow_awakeFromNib(
    _ host: MainFlutterWindow,
  ) -> Void {
    return try! self.executePlatformTask(
      nil,
      {
        self.window = host
        self.channel = FlutterMethodChannel(
          name: "\(try! self.queryApplicationIdentifier())/PlatformIntegrationManager",
          binaryMessenger: (host.contentViewController as! FlutterViewController).engine.binaryMessenger,
        )
        self.channel.setMethodCallHandler({ (call, result) in
          _ = self.executePlatformTaskSwitch(
            false,
            true,
            {
              do {
                let callMethod = call.method
                let callArgument = call.arguments as? Dictionary<String, Any?>
                guard callArgument != nil else {
                  throw NSError(domain: "invalid argument.", code: 0)
                }
                let callResult = try await self.handle(callMethod, callArgument!)
                result(callResult)
              }
              catch {
                let callException = error.localizedDescription
                result(FlutterError(code: "", message: callException, details: nil))
              }
              return
            },
          )
          return
        })
        _ = self.executePlatformTaskSwitch(
          false,
          true,
          {
            try await self.registerNotificationSupport()
            try await self.registerDragDropSupport()
            return
          },
        )
        return
      },
    )
  }

  public func inject_MainFlutterWindow_draggingEntered(
    _ host: MainFlutterWindow,
    _ with_sender: any NSDraggingInfo,
  ) -> NSDragOperation {
    return try! self.executePlatformTask(
      {
        return .init()
      },
      {
        _ = self.executePlatformTaskSwitch(
          false,
          true,
          {
            try await self.invokeReceiveApplicationDragEnter()
            return
          },
        )
        return .init()
      },
    )
  }

  public func inject_MainFlutterWindow_draggingUpdated(
    _ host: MainFlutterWindow,
    _ with_sender: any NSDraggingInfo,
  ) -> NSDragOperation {
    return try! self.executePlatformTask(
      {
        return .init()
      },
      {
        let window = try self.getCurrentWindow()
        let point = window.contentView!.convert(with_sender.draggingLocation, from: nil)
        let locationX = Int((point.x).rounded())
        let locationY = Int((window.contentView!.bounds.height - point.y).rounded())
        _ = self.executePlatformTaskSwitch(
          false,
          true,
          {
            try await self.invokeReceiveApplicationDragOver(locationX, locationY)
            return
          },
        )
        return .link
      },
    )
  }

  public func inject_MainFlutterWindow_draggingExited(
    _ host: MainFlutterWindow,
    _ with_sender: (any NSDraggingInfo)?,
  ) -> Void {
    return try! self.executePlatformTask(
      {
        return
      },
      {
        _ = self.executePlatformTaskSwitch(
          false,
          true,
          {
            try await self.invokeReceiveApplicationDragLeave()
            return
          },
        )
        return
      },
    )
  }

  public func inject_MainFlutterWindow_performDragOperation(
    _ host: MainFlutterWindow,
    _ with_sender: any NSDraggingInfo,
  ) -> Bool {
    return try! self.executePlatformTask(
      {
        return true
      },
      {
        let targetUrl = with_sender.draggingPasteboard.readObjects(forClasses: [NSURL.self], options: [NSPasteboard.ReadingOptionKey.urlReadingFileURLsOnly: true]) as? [URL]
        guard targetUrl != nil else {
          throw NSError(domain: "failed to get url.", code: 0)
        }
        let target = try targetUrl!.map({ (item) in try self.resolveFileUrl(item) })
        _ = self.executePlatformTaskSwitch(
          false,
          true,
          {
            try await self.invokeReceiveApplicationDragDrop(target)
            return
          },
        )
        return true
      },
    )
  }

  // MARK: - handle

  private func handle(
    _ method: String,
    _ argument: Dictionary<String, Any?>,
  ) async throws -> Dictionary<String, Any?> {
    var argumentProxy = argument
    var result: Dictionary<String, Any?> = [:]
    let getArgument = { (name: String) in
      return try self.extractFlutterValueMap(&argumentProxy, name)
    }
    let setResult = { (name: String, value: Any?) in
      return try self.infuseFlutterValueMap(&result, name, value)
    }
    switch method {
    case "check_application_permission":
      let detail = try await self.handleCheckApplicationPermission(
        try self.decodeFlutterValue(try getArgument("name")),
      )
      try setResult("state", try self.encodeFlutterValue(detail))
    case "update_application_permission":
      let _ = try await self.handleUpdateApplicationPermission(
        try self.decodeFlutterValue(try getArgument("name")),
      )
    case "check_application_extension":
      let detail = try await self.handleCheckApplicationExtension(
        try self.decodeFlutterValue(try getArgument("name")),
      )
      try setResult("state", try self.encodeFlutterValue(detail))
    case "update_application_extension":
      let _ = try await self.handleUpdateApplicationExtension(
        try self.decodeFlutterValue(try getArgument("name")),
        try self.decodeFlutterValue(try getArgument("state")),
      )
    case "query_storage_item":
      let detail = try await self.handleQueryStorageItem(
        try self.decodeFlutterValue(try getArgument("type")),
      )
      try setResult("target", try self.encodeFlutterValue(detail))
    case "reveal_storage_item":
      let _ = try await self.handleRevealStorageItem(
        try self.decodeFlutterValue(try getArgument("target")),
      )
    case "pick_storage_item":
      let detail = try await self.handlePickStorageItem(
        try self.decodeFlutterValue(try getArgument("type")),
        try self.decodeFlutterValue(try getArgument("multiply")),
        try self.decodeFlutterValue(try getArgument("location")),
        try self.decodeFlutterValue(try getArgument("name")),
      )
      try setResult("target", try self.encodeFlutterValue(detail))
    case "query_system_theme":
      let detail = try await self.handleQuerySystemTheme(
      )
      try setResult("accent", try self.encodeFlutterValue(detail))
    case "push_system_notification":
      let _ = try await self.handlePushSystemNotification(
        try self.decodeFlutterValue(try getArgument("title")),
        try self.decodeFlutterValue(try getArgument("description")),
      )
    case "query_screen_placement":
      let detail = try await self.handleQueryScreenPlacement(
      )
      try setResult("x", try self.encodeFlutterValue(detail.x))
      try setResult("y", try self.encodeFlutterValue(detail.y))
      try setResult("width", try self.encodeFlutterValue(detail.width))
      try setResult("height", try self.encodeFlutterValue(detail.height))
    case "query_window_placement":
      let detail = try await self.handleQueryWindowPlacement(
      )
      try setResult("x", try self.encodeFlutterValue(detail.x))
      try setResult("y", try self.encodeFlutterValue(detail.y))
      try setResult("width", try self.encodeFlutterValue(detail.width))
      try setResult("height", try self.encodeFlutterValue(detail.height))
    case "update_window_placement":
      let _ = try await self.handleUpdateWindowPlacement(
        try self.decodeFlutterValue(try getArgument("x")),
        try self.decodeFlutterValue(try getArgument("y")),
        try self.decodeFlutterValue(try getArgument("width")),
        try self.decodeFlutterValue(try getArgument("height")),
      )
    default:
      throw NSError(domain: "invalid method.", code: 0)
    }
    return result
  }

  // ----------------

  private func handleCheckApplicationPermission(
    _ name: String,
  ) async throws -> Bool {
    guard name == "storage" || name == "notification" else {
      throw NSError(domain: "invalid name.", code: 0)
    }
    var state = false
    if name == "storage" {
      state = true
    }
    if name == "notification" {
      let settings = await UNUserNotificationCenter.current().notificationSettings()
      state = settings.authorizationStatus == .authorized
    }
    return state
  }

  private func handleUpdateApplicationPermission(
    _ name: String,
  ) async throws -> Void {
    guard name == "storage" || name == "notification" else {
      throw NSError(domain: "invalid name.", code: 0)
    }
    if name == "storage" {
    }
    if name == "notification" {
      try await self.openExternalLink(URL(string: "x-apple.systempreferences:com.apple.Notifications-Settings.extension?id=\(self.queryApplicationIdentifier())")!)
    }
    return
  }

  // ----------------

  private func handleCheckApplicationExtension(
    _ name: String,
  ) async throws -> Bool {
    guard name == "forwarder" else {
      throw NSError(domain: "invalid name.", code: 0)
    }
    var state = false
    if name == "forwarder" {
      let process = Process()
      process.executableURL = URL(fileURLWithPath: "/usr/bin/pluginkit")
      process.arguments = [
        "-m",
        "-i", "\(try self.queryApplicationIdentifier()).Forwarder",
      ]
      let processOutput = Pipe()
      process.standardOutput = processOutput
      try process.run()
      process.waitUntilExit()
      guard process.terminationStatus == 0 else {
        throw NSError(domain: "failed to run pluginkit.", code: 0)
      }
      let processOutputString = String(data: try processOutput.fileHandleForReading.readToEnd()!, encoding: .utf8)!
      state = processOutputString.starts(with: "+")
    }
    return state
  }

  private func handleUpdateApplicationExtension(
    _ name: String,
    _ state: Bool,
  ) async throws -> Void {
    guard name == "forwarder" else {
      throw NSError(domain: "invalid name.", code: 0)
    }
    if name == "forwarder" {
      let process = Process()
      process.executableURL = URL(fileURLWithPath: "/usr/bin/pluginkit")
      process.arguments = [
        "-e", "\(!state ? "ignore" : "use")",
        "-i", "\(try self.queryApplicationIdentifier()).Forwarder",
      ]
      let processOutput = Pipe()
      process.standardOutput = processOutput
      try process.run()
      process.waitUntilExit()
      guard process.terminationStatus == 0 else {
        throw NSError(domain: "failed to run pluginkit.", code: 0)
      }
    }
    return
  }

  // ----------------

  private func handleQueryStorageItem(
    _ type: String,
  ) async throws -> String {
    guard type == "user_home" || type == "application_shared" || type == "application_persistent" || type == "application_temporary" || type == "application_cache" else {
      throw NSError(domain: "invalid type.", code: 0)
    }
    var target: String? = nil
    if type == "user_home" {
      target = "\(try self.resolveFileUrl(FileManager.default.homeDirectoryForCurrentUser))"
    }
    if type == "application_shared" {
      target = "\(try self.resolveFileUrl(FileManager.default.urls(for: .applicationSupportDirectory, in: .userDomainMask).first!))/\(try self.queryApplicationIdentifier())"
    }
    if type == "application_persistent" {
      target = "\(try self.resolveFileUrl(FileManager.default.urls(for: .applicationSupportDirectory, in: .userDomainMask).first!))/\(try self.queryApplicationIdentifier())/persistent"
    }
    if type == "application_temporary" {
      target = "\(try self.resolveFileUrl(FileManager.default.urls(for: .applicationSupportDirectory, in: .userDomainMask).first!))/\(try self.queryApplicationIdentifier())/temporary"
    }
    if type == "application_cache" {
      target = "\(try self.resolveFileUrl(FileManager.default.urls(for: .applicationSupportDirectory, in: .userDomainMask).first!))/\(try self.queryApplicationIdentifier())/cache"
    }
    return target!
  }

  private func handleRevealStorageItem(
    _ target: String,
  ) async throws -> Void {
    let link = URL(fileURLWithPath: target)
    try await self.openExternalLink(link)
    return
  }

  @MainActor
  private func handlePickStorageItem(
    _ type: String,
    _ multiply: Bool,
    _ location: String,
    _ name: String,
  ) async throws -> Array<String> {
    guard type == "load_file" || type == "load_directory" || type == "save_file" else {
      throw NSError(domain: "invalid type.", code: 0)
    }
    var picker: NSSavePanel!
    if type == "load_file" || type == "load_directory" {
      let pickerView = NSOpenPanel()
      pickerView.resolvesAliases = true
      pickerView.canResolveUbiquitousConflicts = true
      pickerView.canDownloadUbiquitousContents = true
      pickerView.isAccessoryViewDisclosed = false
      pickerView.allowsMultipleSelection = multiply
      pickerView.canChooseFiles = type == "load_file"
      pickerView.canChooseDirectories = type == "load_directory"
      picker = pickerView
    }
    if type == "save_file" {
      let pickerView = NSSavePanel()
      pickerView.canSelectHiddenExtension = false
      pickerView.isExtensionHidden = false
      pickerView.showsTagField = false
      pickerView.nameFieldStringValue = name
      picker = pickerView
    }
    picker.showsHiddenFiles = true
    picker.treatsFilePackagesAsDirectories = true
    picker.canCreateDirectories = true
    picker.allowedContentTypes = []
    picker.directoryURL = URL(fileURLWithPath: location)
    var targetUrl: [URL] = []
    if (picker.runModal() == .OK) {
      if type == "load_file" || type == "load_directory" {
        let pickerView = picker as! NSOpenPanel
        targetUrl.append(contentsOf: pickerView.urls)
      }
      if type == "save_file" {
        let pickerView = picker!
        if pickerView.url != nil {
          targetUrl.append(pickerView.url!)
        }
      }
    }
    let target = try targetUrl.map({ (item) in try self.resolveFileUrl(item) })
    return target
  }

  // ----------------

  private func handleQuerySystemTheme(
  ) async throws -> Int? {
    let accentColor = NSColor.controlAccentColor.usingColorSpace(.sRGB)
    guard accentColor != nil else {
      throw NSError(domain: "failed to get color.", code: 0)
    }
    let accent: Int? = {
      return (
        (Int((accentColor!.alphaComponent * 255.0).rounded()) << 24) |
        (Int((accentColor!.redComponent * 255.0).rounded()) << 16) |
        (Int((accentColor!.greenComponent * 255.0).rounded()) << 8) |
        (Int((accentColor!.blueComponent * 255.0).rounded()) << 0)
      )
    }()
    return accent
  }

  // ----------------

  private func handlePushSystemNotification(
    _ title: String,
    _ description: String,
  ) async throws -> Void {
    let content = UNMutableNotificationContent()
    content.title = title
    content.body = description
    content.sound = .default
    let request = UNNotificationRequest(identifier: UUID().uuidString, content: content, trigger: nil)
    try await UNUserNotificationCenter.current().add(request)
    return
  }

  // ----------------

  @MainActor
  private func handleQueryScreenPlacement(
  ) async throws -> (x: Int, y: Int, width: Int, height: Int) {
    let screen = try self.getCurrentScreen()
    let rect = screen.visibleFrame
    let x = Int(rect.origin.x)
    let y = Int(screen.frame.height - (rect.origin.y + rect.size.height))
    let width = Int(rect.size.width)
    let height = Int(rect.size.height)
    return (x, y, width, height)
  }

  @MainActor
  private func handleQueryWindowPlacement(
  ) async throws -> (x: Int, y: Int, width: Int, height: Int) {
    let screen = try self.getCurrentScreen()
    let window = try self.getCurrentWindow()
    let rect = window.convertToScreen(window.contentView!.convert(window.contentView!.bounds, to: nil))
    let x = Int(rect.origin.x)
    let y = Int(screen.frame.height - (rect.origin.y + rect.size.height))
    let width = Int(rect.size.width)
    let height = Int(rect.size.height)
    return (x, y, width, height)
  }

  @MainActor
  private func handleUpdateWindowPlacement(
    _ x: Int,
    _ y: Int,
    _ width: Int,
    _ height: Int,
  ) async throws -> Void {
    let screen = try self.getCurrentScreen()
    let window = try self.getCurrentWindow()
    let rect = window.frameRect(forContentRect: NSRect(x: x, y: (Int(screen.frame.height) - (y + height)), width: width, height: height))
    window.setFrame(rect, display: true)
    return
  }

  // MARK: - invoke

  private func invoke(
    _ method: String,
    _ argument: Dictionary<String, Any?>,
  ) async throws -> Dictionary<String, Any?> {
    let rawResult = try await withCheckedThrowingContinuation({ (rawResultGuard : CheckedContinuation<Any?, Error>) in
      _ = self.executePlatformTaskSwitch(
        true,
        false,
        { @MainActor in
          self.channel.invokeMethod(method, arguments: argument, result: { (rawResultValue : Any?) in
            if let rawError = rawResultValue as? FlutterError {
              rawResultGuard.resume(throwing: NSError(domain: "\(rawError.code): \(rawError.message ?? "")", code: 0))
            }
            else if let rawObject = rawResultValue as? NSObject, rawObject === FlutterMethodNotImplemented {
              rawResultGuard.resume(throwing: NSError(domain: "unimplemented", code: 0))
            }
            else {
              rawResultGuard.resume(returning: rawResultValue)
            }
            return
          })
          return
        },
      )
      return
    })
    let result = rawResult as? Dictionary<String, Any?>
    guard result != nil else {
      throw NSError(domain: "invalid result.", code: 0)
    }
    return result!
  }

  // ----------------

  private func invokeReceivePlatformException(
    _ message: String,
  ) async throws -> Void {
    let _ = try await self.invoke("receive_platform_exception", [
      "message": self.encodeFlutterValue(message),
    ])
    return
  }

  // ----------------

  private func invokeReceiveApplicationLink(
    _ target: String,
  ) async throws -> Void {
    let _ = try await self.invoke("receive_application_link", [
      "target": self.encodeFlutterValue(target),
    ])
    return
  }

  // ----------------

  private func invokeReceiveApplicationDragEnter(
  ) async throws -> Void {
    let _ = try await self.invoke("receive_application_drag_enter", [:])
    return
  }

  private func invokeReceiveApplicationDragOver(
    _ locationX: Int,
    _ locationY: Int,
  ) async throws -> Void {
    let _ = try await self.invoke("receive_application_drag_over", [
      "location_x": self.encodeFlutterValue(locationX),
      "location_y": self.encodeFlutterValue(locationY),
    ])
    return
  }

  private func invokeReceiveApplicationDragLeave(
  ) async throws -> Void {
    let _ = try await self.invoke("receive_application_drag_leave", [:])
    return
  }

  private func invokeReceiveApplicationDragDrop(
    _ target: Array<String>,
  ) async throws -> Void {
    let _ = try await self.invoke("receive_application_drag_drop", [
      "target": self.encodeFlutterValue(target),
    ])
    return
  }

  // MARK: - support

  private func registerNotificationSupport(
  ) async throws -> Void {
    let center = UNUserNotificationCenter.current()
    center.delegate = self
    _ = try? await center.requestAuthorization(options: [.sound, .alert])
    return
  }

  // ----------------

  @MainActor
  private func registerDragDropSupport(
  ) async throws -> Void {
    let window = try self.getCurrentWindow()
    window.registerForDraggedTypes([.fileURL])
    return
  }

  // MARK: - utility

  private func executePlatformTask<TResult>(
    _ fallbackAction: (() -> TResult)?,
    _ taskAction: @escaping () throws -> TResult,
  ) throws -> TResult {
    let task: () throws -> TResult = {
      do {
        return try taskAction()
      }
      catch {
        if fallbackAction == nil {
          throw error
        }
        _ = self.executePlatformTaskSwitch(
          false,
          false,
          {
            try await self.invokeReceivePlatformException("\(error.localizedDescription)")
            return
          },
        )
        return fallbackAction!()
      }
    }
    return try task()
  }

  private func executePlatformTaskSwitch<TResult>(
    _ onMain: Bool,
    _ allowReport: Bool,
    _ taskAction: @escaping () async throws -> TResult,
  ) -> Task<TResult, Error> {
    let task: @Sendable () async throws -> TResult = {
      do {
        return try await taskAction()
      }
      catch {
        if allowReport {
          _ = self.executePlatformTaskSwitch(
            false,
            false,
            {
              try await self.invokeReceivePlatformException("\(error.localizedDescription)")
              return
            },
          )
        }
        throw error
      }
    }
    var result: Task<TResult, Error>? = nil
    if onMain {
      result = Task<TResult, Error> { @MainActor in
        try await task()
      }
    }
    else {
      result = Task<TResult, Error>.detached {
        try await task()
      }
    }
    return result!
  }

  // ----------------

  private func encodeFlutterValue<TValue>(
    _ ripe: TValue,
  ) throws -> Any? {
    return ripe
  }

  private func decodeFlutterValue<TValue>(
    _ raw: Any?,
  ) throws -> TValue {
    let ripe = raw as? TValue
    let nilValue = Optional<Any>.none as? TValue 
    guard ripe != nil || nilValue != nil else {
      throw NSError(domain: "invalid value.", code: 0)
    }
    return ripe!
  }

  private func extractFlutterValueMap(
    _ map: inout Dictionary<String, Any?>,
    _ name: String,
  ) throws -> Any? {
    guard map.index(forKey: name) != nil else {
      throw NSError(domain: "invalid name.", code: 0)
    }
    return map[name] ?? nil
  }

  private func infuseFlutterValueMap(
    _ map: inout Dictionary<String, Any?>,
    _ name: String,
    _ value: Any?,
  ) throws -> Void {
    map[name] = value
    return
  }

  // ----------------

  private func queryApplicationIdentifier(
  ) throws -> String {
    let identifier = Bundle.main.bundleIdentifier
    guard identifier != nil else {
      throw NSError(domain: "failed to get bundle identifier.", code: 0)
    }
    return identifier!
  }

  // ----------------

  private func resolveFileUrl(
    _ url: URL,
  ) throws -> String {
    let urlComponent = NSURLComponents(url: url, resolvingAgainstBaseURL: true)
    guard urlComponent != nil else {
      throw NSError(domain: "invalid url.", code: 0)
    }
    guard urlComponent!.scheme == "file" && urlComponent!.host == "" && urlComponent!.port == nil && urlComponent!.path != nil else {
      throw NSError(domain: "unknown url.", code: 0)
    }
    var path = urlComponent!.path!
    if path.count > 1 && path.last == "/" {
      path.removeLast()
    }
    return path
  }

  @MainActor
  private func openExternalLink(
    _ link: URL,
  ) async throws -> Void {
    guard NSWorkspace.shared.open(link) else {
      throw NSError(domain: "failed to open link.", code: 0)
    }
    return
  }

  @MainActor
  private func getCurrentScreen(
  ) throws -> NSScreen {
    let window = try self.getCurrentWindow()
    let screen = window.screen
    guard screen != nil else {
      throw NSError(domain: "failed to get screen.", code: 0)
    }
    return screen!
  }

  private func getCurrentWindow(
  ) throws -> NSWindow {
    return self.window
  }

  // MARK: - resolve AppleEvent

  @objc
  private func resolveAppleEventForUrl(
    _ event: NSAppleEventDescriptor,
    withReplyEvent replyEvent: NSAppleEventDescriptor,
  ) {
    return try! self.executePlatformTask(
      {
        return
      },
      {
        let link = event.paramDescriptor(forKeyword: AEKeyword(keyDirectObject))?.stringValue
        if link != nil {
          _ = self.executePlatformTaskSwitch(
            false,
            true,
            {
              try await self.invokeReceiveApplicationLink(link!)
              return
            },
          )
        }
        return
      },
    )
  }

  // MARK: - implement UNUserNotificationCenterDelegate

  public func userNotificationCenter(
    _ center: UNUserNotificationCenter,
    willPresent notification: UNNotification,
  ) async -> UNNotificationPresentationOptions {
    return try! self.executePlatformTask(
      {
        return [.sound, .list, .banner]
      },
      {
        return [.sound, .list, .banner]
      },
    )
  }

}
