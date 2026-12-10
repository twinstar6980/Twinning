import '/common.dart';
import '/dependency/dart/ffi.stub.dart' as lib;

final class StubAllocator {

  lib.Pointer<T> call<T>([
    int count = 1,
  ]) => throw UnimplementedException();

  void free(
    lib.Pointer<dynamic> ptr,
  ) => throw UnimplementedException();

}

final StubAllocator calloc = .new();

extension PcwstrExtension on String {

  lib.Pointer<dynamic> toPcwstr(
  ) => throw UnimplementedException();

}
