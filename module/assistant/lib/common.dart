import '/dependency/dart/core.dart' as lib;
import '/dependency/flutter/foundation.dart' as lib;

// ----------------

typedef Void = void;

typedef Object = lib.Object;

typedef Boolean = lib.bool;

typedef Integer = lib.int;

typedef Floater = lib.double;

typedef String = lib.String;

typedef List<E> = lib.List<E>;

typedef Map<K, V> = lib.Map<K, V>;

typedef Exception = lib.Exception;

// ----------------

final class ApplicationInformation {

  static const String identifier = 'com.twinstar.twinning.assistant';

  static const String version = '224';

  static const String name = 'Twinning Assistant';

  static const String developer = 'TwinStar';

  static const String year = '2023-2026';

}

final class SystemChecker {

  static final Boolean isWindows = !lib.kIsWeb && lib.defaultTargetPlatform == lib.TargetPlatform.windows;

  static final Boolean isLinux = !lib.kIsWeb && lib.defaultTargetPlatform == lib.TargetPlatform.linux;

  static final Boolean isMacintosh = !lib.kIsWeb && lib.defaultTargetPlatform == lib.TargetPlatform.macOS;

  static final Boolean isAndroid = !lib.kIsWeb && lib.defaultTargetPlatform == lib.TargetPlatform.android;

  static final Boolean isIphone = !lib.kIsWeb && lib.defaultTargetPlatform == lib.TargetPlatform.iOS;

  static final Boolean isWeb = lib.kIsWeb;

}

// ----------------

class UnreachableException implements Exception {

  // #region constructor

  // ----------------

  UnreachableException(
  );

  // #endregion

  // #region string

  @lib.override
  toString() {
    return 'UnreachableException';
  }

  // #endregion

}

class UnimplementedException implements Exception {

  // #region constructor

  // ----------------

  UnimplementedException(
  );

  // #endregion

  // #region string

  @lib.override
  toString() {
    return 'UnimplementedException';
  }

  // #endregion

}

class UnsupportedException implements Exception {

  // #region constructor

  // ----------------

  UnsupportedException(
  );

  // #endregion

  // #region string

  @lib.override
  toString() {
    return 'UnsupportedException';
  }

  // #endregion

}

class AssertionException implements Exception {

  // #region constructor

  final String? expression;

  // ----------------

  AssertionException(
    String? expression,
  ) :
    this.expression = expression;

  // #endregion

  // #region string

  @lib.override
  toString() {
    return 'AssertionException${this.expression == null ? '' : ': ${this.expression}'}';
  }

  // #endregion

}

Void assertTest(
  Boolean condition, {
  String? expression = null,
}) {
  if (!condition) {
    throw AssertionException(expression);
  }
  return;
}

// ----------------

extension CommonObjectExtension<TSelf extends Object> on TSelf {

  TResult selfLet<TResult>(
    TResult Function(TSelf it) action,
  ) {
    return action(this);
  }

  TSelf selfAlso(
    Void Function(TSelf it) action,
  ) {
    action(this);
    return this;
  }

  // ----------------

  TTarget as<TTarget>(
  ) {
    return this as TTarget;
  }

}
