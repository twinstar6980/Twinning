import '/common.dart';
import '/dependency/dart/typed_data.dart' as lib;

// ----------------

typedef Void = void;

final class Bool {
  const Bool();
}

final class Uint8 {
  const Uint8();
}

final class Size {
  const Size();
}

abstract class Struct {
}

class Pointer<T> {

  Pointer._opaque();

  factory Pointer.fromAddress(
    int address,
  ) => throw UnimplementedException();

  T get ref => throw UnimplementedException();

  bool get value => throw UnimplementedException();
  set value(bool v) => throw UnimplementedException();

  Pointer<T> operator +(
    int offset,
  ) => throw UnimplementedException();

  lib.Uint8List asTypedList(
    int length,
  ) => throw UnimplementedException();

  F asFunction<F extends Function>(
  ) => throw UnimplementedException();

}

final Pointer<Never> nullptr = Pointer<Never>._opaque();

int sizeOf<T>(
) => throw UnimplementedException();

abstract class NativeFunction<T extends Function> {
}

class NativeCallable<T extends Function> {

  factory NativeCallable.isolateLocal(
    T callback,
  ) => throw UnimplementedException();

  Pointer<NativeFunction<T>> get nativeFunction => throw UnimplementedException();

  void close(
  ) => throw UnimplementedException();

}

class DynamicLibrary {

  factory DynamicLibrary.open(
    String path,
  ) => throw UnimplementedException();

  Pointer<T> lookup<T>(
    String symbolName,
  ) => throw UnimplementedException();

  void close(
  ) => throw UnimplementedException();

}
