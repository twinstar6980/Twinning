import '/common.dart';
import '/dependency/dart/async.dart' as lib;

// ----------------

class SendPort {

  void send(
    Object? message,
  ) => throw UnimplementedException();

}

class ReceivePort extends Stream<Object?> {

  ReceivePort();

  SendPort get sendPort => throw UnimplementedException();

  void close(
  ) => throw UnimplementedException();

  @override
  lib.StreamSubscription<Object?> listen(
    void Function(Object? event)? onData, {
    Function? onError,
    void Function()? onDone,
    bool? cancelOnError,
  }) => throw UnimplementedException();

}

class Isolate {

  static const int immediate = 0;

  static Future<Isolate> spawn(
    Function entryPoint,
    Object? message,
  ) async => throw UnimplementedException();

  Future<void> kill({
    int priority = 0,
  }) async => throw UnimplementedException();

}
