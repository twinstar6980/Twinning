import '/common.dart';
import '/utility/convert_helper.dart';
import '/utility/storage_path.dart';
import '/utility/storage_helper.dart';
import '/utility/json_helper.dart';
import '/widget/export.dart';
import '/view/popcap_animation_viewer/model.dart' as model;
import '/dependency/dart/ui.dart' as lib;
import '/dependency/dart/math.dart' as lib;
import '/dependency/dart/collection.dart' as lib;

// ----------------

class VisualHelper {

  // #region utility

  static String parseImageFileName(
    String value,
  ) {
    var result = value;
    var indexA1 = result.indexOf('(');
    var indexA2 = result.indexOf(')');
    if (indexA1 != -1 || indexA2 != -1) {
      assertTest(indexA1 != -1 && indexA2 != -1 && indexA1 < indexA2);
      result = result.substring(0, indexA1) + result.substring(indexA2 + 1, null);
    }
    var indexB1 = result.indexOf('\$');
    if (indexB1 != -1) {
      assertTest(indexA1 == -1 && indexA2 == -1);
      result = result.substring(indexB1 + 1, null);
    }
    var indexC1 = result.indexOf('[');
    var indexC2 = result.indexOf(']');
    if (indexC1 != -1 || indexC2 != -1) {
      assertTest(indexC1 != -1 && indexC2 != -1 && indexC1 < indexC2);
      result = result.substring(0, indexC1) + result.substring(indexC2 + 1, null);
    }
    var indexD1 = result.indexOf('|');
    if (indexD1 != -1) {
      result = result.substring(0, indexD1);
    }
    return result;
  }

  static List<({String name, Integer begin, Integer end})> parseSpriteFrameLabel(
    model.Sprite sprite,
  ) {
    var result = <({String name, Integer begin, Integer end})>[];
    var currentFrameLabel = <({String name, Integer begin})>[];
    for (var frameIndex = 0; frameIndex < sprite.frame.length; frameIndex++) {
      var frame = sprite.frame[frameIndex];
      if (frame.label != null) {
        currentFrameLabel.add((name: frame.label!, begin: frameIndex));
      }
      if (frame.stop) {
        for (var item in currentFrameLabel) {
          result.add((name: item.name, begin: item.begin, end: frameIndex));
        }
        currentFrameLabel.clear();
      }
    }
    return result;
  }

  // ----------------

  static model.Image selectImage(
    model.Animation animation,
    Integer         index,
  ) {
    var result = null as model.Image?;
    if (0 <= index && index < animation.image.length) {
      result = animation.image[index];
    }
    else {
      throw Exception();
    }
    return result;
  }

  static model.Sprite selectSprite(
    model.Animation animation,
    Integer         index,
  ) {
    var result = null as model.Sprite?;
    if (0 <= index && index < animation.sprite.length) {
      result = animation.sprite[index];
    }
    else if (index == animation.sprite.length) {
      result = animation.mainSprite!;
    }
    else {
      throw Exception();
    }
    return result;
  }

  // ----------------

  static Future<StoragePath?> checkAnimationFilePath(
    StoragePath path,
  ) async {
    var nameRule = RegExp(r'(\.pam\.json)$', caseSensitive: false);
    return !nameRule.hasMatch(path.name() ?? '') ? null : path;
  }

  static Future<StoragePath?> checkAnimationDirectoryPath(
    StoragePath path,
  ) async {
    var nameRule = RegExp(r'(\.pam\.json)$', caseSensitive: false);
    var animationFile = await StorageHelper.listDirectory(path, 1, true, false, true, false);
    animationFile = animationFile.where((it) => nameRule.hasMatch(it.name() ?? '')).toList();
    return animationFile.length != 1 ? null : path.push(animationFile.first);
  }

  // #endregion

  // #region visualize

  static const Floater animationTimeEpsilon = 1.0e-9;

  static Animation<Floater> makeAnimationDriver(
    Animation<Floater> parent,
    Integer            countOfParent,
    Integer            countOfSelf,
    Integer            indexOfFirst,
  ) {
    return parent.drive(_FrameLoopTween(
      countOfParent: countOfParent,
      countOfSelf: countOfSelf,
      indexOfFirst: indexOfFirst,
    ));
  }

  // ----------------

  static Matrix4 _makeMatrix(
    model.VariantTransform variant,
  ) {
    var result = null as Matrix4?;
    if (variant.value is model.TranslateTransform) {
      var value = variant.value.as<model.TranslateTransform>();
      result = .new(
        1, 0, 0, 0,
        0, 1, 0, 0,
        0, 0, 1, 0,
        value.x, value.y, 0, 1,
      );
    }
    if (variant.value is model.RotateTranslateTransform) {
      var value = variant.value.as<model.RotateTranslateTransform>();
      var valueCos = lib.cos(value.angle);
      var valueSin = lib.sin(value.angle);
      result = .new(
        valueCos, valueSin, 0, 0,
        -valueSin, valueCos, 0, 0,
        0, 0, 1, 0,
        value.x, value.y, 0, 1,
      );
    }
    if (variant.value is model.MatrixTranslateTransform) {
      var value = variant.value.as<model.MatrixTranslateTransform>();
      result = .new(
        value.a, value.b, 0, 0,
        value.c, value.d, 0, 0,
        0, 0, 1, 0,
        value.x, value.y, 0, 1,
      );
    }
    return result!;
  }

  static ColorFilter _makeColor(
    model.Color value,
  ) {
    return .mode(.from(
      alpha: value.alpha,
      red: value.red,
      green: value.green,
      blue: value.blue,
    ), .modulate);
  }

  // ----------------

  static Widget visualizeImage(
    model.Animation                                                 animation,
    Map<String, ({lib.Image image, Integer width, Integer height})> texture,
    model.Image                                                     image,
  ) {
    var textureData = texture[image.name];
    return BoxContainer.of(
      transform: VisualHelper._makeMatrix(image.transform),
      child: textureData == null
        ? null
        : ImageView.of(
          fit: .fill,
          width: (image.size?.width ?? textureData.width).toDouble(),
          height: (image.size?.height ?? textureData.height).toDouble(),
          source: textureData.image,
        ),
    );
  }

  static Widget visualizeSprite(
    model.Animation                                                 animation,
    Map<String, ({lib.Image image, Integer width, Integer height})> texture,
    model.Sprite                                                    sprite,
    List<Boolean>                                                   imageFilter,
    List<Boolean>                                                   spriteFilter,
    Animation<Floater>                                              driver,
  ) {
    var layerList = lib.SplayTreeMap<Integer, _VisualLayer?>();
    var frameIndex = 0;
    for (var frame in sprite.frame) {
      for (var action in frame.remove) {
        assertTest(layerList.containsKey(action.index));
        var layer = layerList[action.index];
        if (layer == null) {
          continue;
        }
        assertTest(!layer.isRemoved);
        layer.isRemoved = true;
      }
      for (var action in frame.append) {
        assertTest(!layerList.containsKey(action.index));
        var skip = !action.sprite ? !imageFilter[action.resource] : !spriteFilter[action.resource];
        var layer = layerList[action.index] = skip ? null : .new();
        if (layer == null) {
          continue;
        }
        var subView = !action.sprite
          ? VisualHelper.visualizeImage(
            animation,
            texture,
            VisualHelper.selectImage(animation, action.resource),
          )
          : VisualHelper.visualizeSprite(
            animation,
            texture,
            VisualHelper.selectSprite(animation, action.resource),
            imageFilter,
            spriteFilter,
            VisualHelper.makeAnimationDriver(
              driver,
              sprite.frame.length,
              VisualHelper.selectSprite(animation, action.resource).frame.length,
              frameIndex,
            ),
          );
        layer.view = AnimatedBuilder(
          animation: driver,
          builder: (context, child) {
            var index = driver.value.truncate();
            var property = layer.property[index];
            return property == null
              ? BoxContainer.none()
              : BoxContainer.of(
                transform: property.transform,
                colorFilter: property.color,
                child: subView,
              );
          },
        );
        layer.property = .filled(sprite.frame.length, null);
        layer.property[frameIndex] = (
          transform: VisualHelper._makeMatrix(.new(value: model.TranslateTransform(x: 0.0, y: 0.0))),
          color: VisualHelper._makeColor(.new(red: 1.0, green: 1.0, blue: 1.0, alpha: 1.0)),
        );
        layer.isRemoved = false;
        layer.isChanged = true;
      }
      for (var action in frame.change) {
        assertTest(layerList.containsKey(action.index));
        var layer = layerList[action.index];
        if (layer == null) {
          continue;
        }
        assertTest(!layer.isRemoved);
        if (layer.isChanged) {
          layer.property[frameIndex] = (
            transform: VisualHelper._makeMatrix(action.transform),
            color: action.color != null ? VisualHelper._makeColor(action.color!) : layer.property[frameIndex]!.color,
          );
        }
        else {
          layer.property[frameIndex] = (
            transform: VisualHelper._makeMatrix(action.transform),
            color: action.color != null ? VisualHelper._makeColor(action.color!) : layer.property[frameIndex - 1]!.color,
          );
        }
        layer.isChanged = true;
      }
      for (var layer in layerList.values) {
        if (layer == null) {
          continue;
        }
        if (layer.isRemoved) {
          continue;
        }
        if (layer.isChanged) {
          layer.isChanged = false;
          continue;
        }
        layer.property[frameIndex] = layer.property[frameIndex - 1]!;
      }
      frameIndex++;
    }
    return StackContainer.of(fit: .passthrough, [
      ...layerList.values.nonNulls.map((value) => value.view),
    ]);
  }

  // #endregion

  // #region load

  static Future<model.Animation> loadAnimation(
    StoragePath file,
  ) async {
    return model.ModelHelper.parseDataFromJson(await JsonHelper.decodeFile(file));
  }

  static Future<Map<String, ({lib.Image image, Integer width, Integer height})>> loadTexture(
    StoragePath     directory,
    model.Animation animation,
  ) async {
    var result = <String, ({lib.Image image, Integer width, Integer height})>{};
    for (var image in animation.image) {
      var textureFile = directory.join('${VisualHelper.parseImageFileName(image.name)}.png');
      if (!await StorageHelper.existFile(textureFile)) {
        continue;
      }
      var textureData = await StorageHelper.readFileData(textureFile);
      var texture = await ConvertHelper.parseImageFromData(textureData, isPng: true);
      var textureDescriptor = await lib.ImageDescriptor.encoded(await .fromUint8List(textureData));
      result[image.name] = (image: texture, width: textureDescriptor.width, height: textureDescriptor.height);
    }
    return result;
  }

  // #endregion

}

class _VisualLayer {
  late Widget                                          view;
  late List<({Matrix4 transform, ColorFilter color})?> property;
  late Boolean                                         isRemoved;
  late Boolean                                         isChanged;
}

class _FrameLoopTween extends Animatable<Floater> {

  // #region constructor

  final Integer countOfParent;

  final Integer countOfSelf;

  final Integer indexOfFirst;

  // ----------------

  _FrameLoopTween({
    required this.countOfParent,
    required this.countOfSelf,
    required this.indexOfFirst,
  });

  // #endregion

  // #region implement Animatable

  @override
  transform(t) {
    return ((t.truncate() - this.indexOfFirst) % this.countOfSelf).toDouble();
  }

  // #endregion

}
