// ignore_for_file: non_constant_identifier_names, constant_identifier_names

import '/common.dart';

const int FILE_ATTRIBUTE_DIRECTORY = 0;

const int SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE = 0;

const int SYMBOLIC_LINK_FLAG_DIRECTORY = 0;

({int value}) GetFileAttributes(
  dynamic lpFileName,
) => throw UnimplementedException();

({bool value}) CreateSymbolicLink(
  dynamic lpSymlinkFileName,
  dynamic lpTargetFileName,
  dynamic dwFlags,
) => throw UnimplementedException();
