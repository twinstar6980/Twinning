import '/common.dart';
import '/dependency/dart/typed_data.dart' as lib;

// ----------------

final class FileSystemEntityType {

  const FileSystemEntityType();

  static const notFound = FileSystemEntityType();

  static const file = FileSystemEntityType();

  static const directory = FileSystemEntityType();

  static const link = FileSystemEntityType();

}

final class FileMode {

  const FileMode();

  static const read = FileMode();

  static const write = FileMode();

  static const append = FileMode();

  static const writeOnly = FileMode();

  static const writeOnlyAppend = FileMode();

}

abstract class FileSystemEntity {

  String get path;

  Future<void> delete({
    bool recursive = false,
  });

  Future<FileSystemEntity> rename(
    String newPath,
  );

  static Future<FileSystemEntityType> type(
    String path, {
    required bool followLinks,
  }) async => throw UnimplementedException();

}

class RandomAccessFile {

  Future<void> close(
  ) async => throw UnimplementedException();

  Future<int> length(
  ) async => throw UnimplementedException();

  Future<int> readInto(
    lib.Uint8List buffer,
  ) async => throw UnimplementedException();

  Future<RandomAccessFile> writeFrom(
    lib.Uint8List buffer, [
    int start = 0,
    int? end,
  ]) async => throw UnimplementedException();

  Future<RandomAccessFile> setPosition(
    int position,
  ) async => throw UnimplementedException();

  Future<RandomAccessFile> truncate(
    int length,
  ) async => throw UnimplementedException();

}

class File extends FileSystemEntity {

  @override
  final String path;

  File(
    this.path,
  );

  Future<void> create({
    bool recursive = false,
  }) async => throw UnimplementedException();

  @override
  Future<void> delete({
    bool recursive = false,
  }) async => throw UnimplementedException();

  @override
  Future<FileSystemEntity> rename(
    String newPath,
  ) async => throw UnimplementedException();

  Future<int> length(
  ) async => throw UnimplementedException();

  Future<RandomAccessFile> open({
    FileMode mode = .read,
  }) async => throw UnimplementedException();

  Stream<lib.Uint8List> openRead(
  ) => throw UnimplementedException();

}

class Directory extends FileSystemEntity {

  @override
  final String path;

  Directory(
    this.path,
  );

  Future<void> create({
    bool recursive = false,
  }) async => throw UnimplementedException();

  @override
  Future<void> delete({
    bool recursive = false,
  }) async => throw UnimplementedException();

  @override
  Future<FileSystemEntity> rename(
    String newPath,
  ) async => throw UnimplementedException();

  Stream<FileSystemEntity> list({
    bool recursive = false,
    bool followLinks = true,
  }) => throw UnimplementedException();

}

class Link extends FileSystemEntity {

  @override
  final String path;

  Link(
    this.path,
  );

  Future<void> create(
    String target, {
    bool recursive = false,
  }) async => throw UnimplementedException();

  @override
  Future<void> delete({
    bool recursive = false,
  }) async => throw UnimplementedException();

  @override
  Future<FileSystemEntity> rename(
    String newPath,
  ) async => throw UnimplementedException();

  Future<String> target(
  ) async => throw UnimplementedException();

}

void sleep(
  Duration duration,
) => throw UnimplementedException();
