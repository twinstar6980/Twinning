import '/common.dart';
import '/utility/wrapper.dart';
import '/widget/export.dart';
import '/view/core_command_sender/configuration.dart';
import '/view/core_command_sender/value_expression.dart';
import '/view/core_command_sender/argument_bar.dart';
import '/dependency/package/collection.dart' as lib;

// ----------------

class CommandPanel extends StatelessWidget {

  const CommandPanel({
    super.key,
    required this.orderIndex,
    required this.groupConfiguration,
    required this.itemConfiguration,
    required this.batch,
    required this.argument,
    required this.expanded,
    required this.onRemove,
    required this.onForward,
  });

  // ----------------

  final Integer                         orderIndex;
  final MethodGroupConfiguration        groupConfiguration;
  final MethodConfiguration             itemConfiguration;
  final Wrapper<Boolean>                batch;
  final List<Wrapper<ValueExpression?>> argument;
  final Wrapper<Boolean>                expanded;
  final Void Function()                 onRemove;
  final Void Function()                 onForward;

  // ----------------

  @override
  build(context) {
    return StatefulBuilder(
      builder: (context, setState) => StyledCard.elevated(
        padding: .fromLTRB(16, 8, 16, 16),
        content: FlexContainer.vertical([
          FlexContainer.horizontal([
            Gap.horizontal(8),
            StyledText.custom(
              '${this.groupConfiguration.name} - ${this.itemConfiguration.name}',
              tooltip: true,
              typography: .titleMedium,
            ).withFlexExpanded(),
            Gap.horizontal(8),
            StyledIconButton.standard(
              tooltip: !this.expanded.value ? 'Expand' : 'Collapse',
              icon: IconView.of(!this.expanded.value ? IconSet.keyboard_arrow_down : IconSet.keyboard_arrow_up),
              onPressed: (context) async {
                this.expanded.value = !this.expanded.value;
                await refreshState(setState);
              },
            ),
            Gap.horizontal(4),
            StyledIconButton.standard(
              tooltip: 'Move',
              icon: IconView.of(IconSet.swap_vert),
              onPressed: (context) async {
              },
            ).withReorderableItemContainer(
              index: this.orderIndex,
            ),
            Gap.horizontal(4),
            StyledIconButton.standard(
              tooltip: 'Remove',
              icon: IconView.of(IconSet.clear_all),
              onPressed: (context) async {
                if (this.argument.every((value) => value.value == null) || await MoreModalDialogExtension.showForConfirm(context, 'Remove')) {
                  this.onRemove();
                }
              },
            ),
            Gap.horizontal(4),
          ]),
          StyledDivider.standard(direction: .horizontal),
          ...this.itemConfiguration.argument.mapIndexed((argumentIndex, argumentConfiguration) => BoxContainer.of(
            margin: !this.expanded.value && this.argument[argumentIndex].value == null ? .zero : .fromLTRB(0, 8, 0, 8),
            child: ArgumentBar(
              name: argumentConfiguration.name,
              type: argumentConfiguration.type,
              option: argumentConfiguration.option?.map((value) => ValueExpressionHelper.parseArgumentValueJson(argumentConfiguration.type, value)).toList(),
              value: this.argument[argumentIndex],
              batch: this.batch.value && (this.itemConfiguration.batch?.contains(argumentConfiguration.identifier) ?? false),
              expanded: this.expanded.value,
            ),
          )),
          if (!this.expanded.value && this.argument.where((value) => value.value != null).isEmpty) ...[
            Gap.vertical(16),
          ],
          if (!this.expanded.value) ...[
            StyledDivider.standard(direction: .horizontal),
          ],
          Gap.vertical(8),
          FlexContainer.horizontal([
            Gap.expanded(),
            StyledBadge.standard(
              label: StyledText.inherit('${this.itemConfiguration.preset.nonNulls.length}'),
              child: StyledButton.outlined(
                tooltip: 'Preset',
                content: IconView.of(IconSet.flash_on),
                onPressed: (context) async {
                  var preset = await StyledMenuExtension.show<PresetConfiguration>(context, StyledMenu.standard(
                    position: .under,
                    content: this.itemConfiguration.preset.map((preset) => preset == null ? null : StyledMenuItem.standard(
                      value: preset,
                      content: StyledText.inherit(tooltip: true, preset.name),
                    )),
                  ));
                  if (preset != null) {
                    for (var argument in preset.argument.entries) {
                      var argumentIndex = this.itemConfiguration.argument.indexWhere((value) => value.identifier == argument.key);
                      assertTest(argumentIndex != -1);
                      this.argument[argumentIndex] = .of(ValueExpressionHelper.parseArgumentValueJson(this.itemConfiguration.argument[argumentIndex].type, argument.value));
                    }
                    await refreshState(setState);
                  }
                },
              ),
            ),
            Gap.horizontal(8),
            StyledButton.filledTonal(
              enabled: this.itemConfiguration.batch != null,
              tooltip: 'Batch',
              content: IconView.of(IconSet.layers, fill: !this.batch.value ? 0 : 1),
              onPressed: (context) async {
                this.batch.value = !this.batch.value;
                await refreshState(setState);
              },
            ),
            Gap.horizontal(8),
            StyledButton.filled(
              icon: IconView.of(IconSet.send, fill: 1),
              content: StyledText.inherit('Forward'),
              onPressed: (context) async {
                this.onForward();
              },
            ),
          ]),
        ]),
      ),
    );
  }

}
