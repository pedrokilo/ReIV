"""Register only source-matching isolated reconstruction evidence.

This does not certify native replacements or complete class reconstruction.
"""
import hashlib
import json
import sys
import os
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
CANONICAL = 'ab21c0d90d2ca1c697785aca9dcf44635e1f8d48aa0df1d737e9190bddf0cb4c'

def read(path):
    return json.loads((ROOT / path).read_text(encoding='utf-8-sig'))

def revalidated(evidence_path):
    """True si cpp-split-revalidation.json cubre esta evidencia y los hashes actuales de CPlayerPed.h/.cpp coinciden."""
    path = ROOT / 'reversing/CPlayerPed/evidence/cpp-split-revalidation.json'
    if not path.exists():
        return False
    data = json.loads(path.read_text(encoding='utf-8'))
    item = data.get('items', {}).get(evidence_path)
    return bool(item) and data.get('passed') is True and all(
        hashlib.sha256((ROOT / p).read_bytes()).hexdigest() == d for p, d in item['sources'].items())

def main():
    groups = [
        ('CPlayerPed.h', 'reversing/CPlayerPed/evidence/destruction-validation.json', [('Destroy', '005C1E60'), ('DestroyDeleting', '005C2260')]),
        ('CPlayerPed.h', 'reversing/CPlayerPed/evidence/control-validation.json', [('ApplyModel', '005C0AA0'), ('CreateControl', '005C1E10')]),
        ('CPlayerPed.h', 'reversing/CPlayerPed/evidence/counter-validation-summary.json', [('UpdateCounter', '005BE610'), ('UpdateSlot73', '005BE770')]),
        ('CPlayerPed.h', 'reversing/PlayerPedProtectedValue/native-summary.json', [('SetProtectedAndFlags', '005C1CF0'), ('SetProtectedAndFlagsWithUnused', '005C1D20'), ('AddProtectedAndFlags', '005C1D50'), ('GetPlayerProtected', '005C1CE0')]),
        ('CPlayerPed.h', 'reversing/CPlayerPed/evidence/constructor-validation-summary.json', [('Construct', '005C1910')]),
        ('CPlayerPed.h', 'reversing/CPlayerPed/evidence/update-validation.json', [('UpdateIsolated', '005C0B00')]),
        ('CPlayerPed.h', 'reversing/CPlayerPed/evidence/model-reset-validation.json', [('ResetModelState', '005BF660')]),
        ('CPlayerPed.h', 'reversing/CPlayerPed/evidence/nonvirtual-validation-summary.json', [('ResolveIfPlayerFlags', '005BE5D0'), ('CallBlockIfPlayerFlags', '005BEE70'), ('InitializeRelations', '005BE4C0')]),
        ('CPlayerPed.h', 'reversing/PlayerPedStateHelpers/native-summary.json', [('ClearState3D8', '005BF070'), ('StoreQuery7', '005BF2D0'), ('StoreQuery8AndClearFlag', '005BF310')]),
        ('CPlayerPed.h', 'reversing/CPlayerPed/evidence/reference-clear-validation.json', [('ClearReferenceE74', '005BEED0')]),
        ('CPlayerPed.h', 'reversing/CPlayerPed/evidence/value-adjustment-validation.json', [('AdjustValueIsolated', '005BFD80')]),
        ('CPlayerPed.h', 'reversing/CPlayerPed/evidence/input-selection-validation.json', [('SelectInputIsolated', '005BE7D0')]),
        ('CPlayerPed.h', 'reversing/CPlayerPed/evidence/receiver-helpers-validation.json', [('TestEitherPredicate', '005BE5F0'), ('DispatchPairFirstRaw', '005BEEF0'), ('DispatchPairSecondRaw', '005BEF20'), ('DispatchRelatedRaw', '005BEF70'), ('TestActionAllowed', '005BE790')]),
        ('CPlayerPed.h', 'reversing/CPlayerPed/evidence/related-flags-validation.json', [('UpdateRelatedFlagsRaw', '005BF250')]),
        ('CPlayerPed.h', 'reversing/CPlayerPed/evidence/actions-validation.json', [('ActInRangeIsolated', '005C1F90')]),
        ('CPlayerPed.h', 'reversing/CPlayerPed/evidence/actions-validation.json', [('RequestActionIsolated', '005C2180')]),
    ]
    # CPed vtable slots that CPlayerPed inherits unchanged. Each is catalogued for
    # both owners: it is a CPed body and a destination of the CPlayerPed table.
    # Each class counts a destination once; the global entry count is per owner and RVA.
    inherited = [
        ('reversing/CPlayerPed/evidence/inherited-slots-validation.json', [('ReturnFalseSlot9', '001FDCD0'), ('SetFlag24Bit5AndForward', '0049E4B0'), ('ForwardToObjects7C0', '0049C560'), ('GetHeightWithOffsetFC', '005E0490'), ('GetMatrixRow20', '005E0660'), ('GetMatrixRow10', '005E0690'), ('ReturnTrueSlot28', '00307920'), ('ReturnFalseSlot30', '00047970'), ('EmptySlot37', '00150FF0'), ('GetField7C4', '00047C10'), ('GetField7BC', '00047C00'), ('EmptySlot49', '00149100'), ('GetField21C', '00047B90'), ('DispatchByByte6C', '004AC520'), ('GetInvertedBit3Field118', '00047B20'), ('SetVectorSlot2', '00648E40'), ('GetVectorSlot59', '006477F0'), ('ReturnOneSlot66', '00047B40'), ('CopyBlock200', '00047B50'), ('SyncFlagsFromObjectB40', '0049DCE0')]),
        ('reversing/CPed/evidence/virtual-slots-validation.json', [('ForwardSlot13', '00047BA0'), ('RunDrawableCallsSlot16', '0049C520'), ('ForwardSlot17', '0049C5A0'), ('RefreshObject224Slot32', '0049D360'), ('ForwardSlot38', '004A3EC0'), ('ResetAndForwardSlot69', '004A9070'), ('DispatchRelatedSlot44', '004AAC30'), ('ForwardSlot72', '005BE780'), ('LookupIndex48Slot7', '005E0410'), ('ReleaseIndex48Slot8', '005E0440'), ('TransformSlot20', '005E05C0'), ('TransformAndHeightSlot23', '005E0610'), ('FilterArgumentSlot15', '005E69E0'), ('DetachObject1BCSlot68', '00648550'), ('NotifyObject38Slot43', '0049C100'), ('CollectRelatedSlot46', '0049C200'), ('CheckObject7C4Slot57', '0049EFE0'), ('CheckDistance7C4Slot45', '0049F050'), ('UpdateMember80Slot54', '004A3250'), ('PreUpdateSlot33', '004A3850'), ('TransformPointSlot21', '005E04D0'), ('CollectFromMembersSlot18', '005E18A0'), ('ReleaseList70Slot6', '005E1ED0'), ('SetMatrixSlot1', '00648EB0'), ('UpdateFlags118Slot64', '00649650')]),
    ]
    groups += [('CPed.h', evidence_path, methods) for evidence_path, methods in inherited]
    # Small CPed slots that CPlayerPed overrides: catalogued for CPed only. Slot 34
    # is inherited, so it is catalogued for both owners.
    small = 'reversing/CPed/evidence/small-slots-validation.json'
    groups += [('CPed.h', small, [('ResetBlockE0Slot34', '005E1B70')]),
               ('CPed.h:own', small, [('DeletingSlot0', '004ACAC0'), ('ForwardSlot14', '004AC500'), ('CreateObject6CSlot47', '00047BB0'), ('ReturnOneSlot48', '0034BEB0'), ('ForwardFloatSlot60', '004AC150'), ('ForwardFloatSlot61', '004AC180'), ('ForwardFloatSlot62', '004AC1B0'), ('GetField1F0', '00047B30'), ('UpdateMembersSlot73', '004A3990'), ('GetGlobalSlot75', '00047C20'), ('GetAddressSlot76', '00047C30'), ('GetAddressSlot77', '00047C40')])]
    # Large CPed slots: 29 is overridden by CPlayerPed; the others are inherited.
    large = 'reversing/CPed/evidence/large-slots-validation.json'
    groups += [('CPed.h', large, [('SetHeadingSlot3', '0049ED00'), ('AddToSectorsSlot5', '005E9E10'), ('ComputeRectSlot26', '005E06C0')]),
               ('CPed.h:own', large, [('UpdateSlot29', '004AADC0')])]
    # Slots 4, 35, 39 and 42, inherited. Their bank has two approved relaxations,
    # so their catalog scope is the one stated by the evidence.
    residue = 'reversing/CPed/evidence/residue-slots-validation.json'
    groups += [('CPed.h', residue, [('AddToSectorsSlot4', '005E1960'), ('CreateEffectsSlot35', '004A3B30'), ('GetPositionSlot39', '004A5060'), ('CreateMembers7BCSlot42', '004A6780')])]
    # Slots 27, 31, 65 and 70, inherited; same two approved relaxations.
    final = 'reversing/CPed/evidence/final-slots-validation.json'
    groups += [('CPed.h', final, [('ComputeBoundingBoxSlot27', '005E0BD0'), ('ResetAtPositionSlot31', '004A8CC0'), ('ProcessSlot65', '004A7D70'), ('UpdateAttachmentSlot70', '004AC540')])]
    # Slots 51 and 58, inherited; same two approved relaxations.
    ground = 'reversing/CPed/evidence/ground-slots-validation.json'
    groups += [('CPed.h', ground, [('UpdateEffectsSlot51', '004A8340'), ('UpdateGroundSlot58', '004A15E0')])]
    # Non-virtual methods (reversing/CPed/run-methods.ps1).
    methods_evidence = 'reversing/CPed/evidence/methods-validation.json'
    groups += [('CPed.h:own', methods_evidence, [('GetByteA71', '0049C0F0'), ('SetByteA71', '0049C0E0'), ('SetFieldBB0To1B6', '0049CE20'), ('GetBlock60Of228', '000389D0'), ('SetFloatAB0', '0049D0F0'), ('SetFloatAB4', '0049D110'), ('GetFieldB40IfFlag26C', '00026AB0'), ('SetState7C8', '0049C390'), ('AttachMember7C0', '0049C350'), ('AttachMember7C4', '0049C370'), ('QueryObjectB40', '0049DFB0'), ('SetTimedFloatA74', '0049D040'), ('ReleaseListD68', '0049E070'), ('ExpireState7C8', '004AACD0'), ('TestState210', '00044410'), ('CompareIndex264', '004A5700'), ('TestFlags26C', '00026A30'), ('ReleaseObjectD78', '0049DC70'), ('ReleaseSlotD30', '0049C980'), ('DetachObjectB40', '0049D8F0'), ('SetThresholdFlags214', '0049E5A0'), ('ReleaseState264', '004AA480'), ('DispatchTask38', '004AAC50'), ('UpdateMember7C4', '0049C2C0'), ('TestAvailability', '004A33F0'), ('ApplyHeadingAB0', '004A28B0')]),
               ('CPlayerPed.h', methods_evidence, [('SetInfoFlag200', '005BFCC0'), ('SetInfoFlag400', '005BFD20')])]
    # Non-virtual routines, second group (reversing/CPed/run-routines.ps1).
    routines = 'reversing/CPed/evidence/routines-validation.json'
    groups += [('CPed.h:own', routines, [('UpdateFloatD38', '004A0720'), ('ApplyScaledVectorA90', '0049D270'), ('SetState264', '004AC9D0'), ('CopyMatrix', '004A4D00'), ('UpdateStateB90', '004A08A0'), ('UpdateVectorBE0', '0049FE30'), ('UpdateHandle7A8', '00046970')]),
               ('CPlayerPed.h', routines, [('ScanNearbyEntries', '005BFAF0')])]
    owners = {'CPed.h': ('CPlayerPed', 'CPed'), 'CPed.h:own': ('CPed',)}
    catalog_path = 'reversing/HookRegistry/catalog.json'
    catalog = read(catalog_path)
    if '--runtime' in sys.argv:
        evidence_path = 'reversing/CPlayerPed/evidence/runtime-summary.json'
        evidence = read(evidence_path)
        assert evidence['passed'] and evidence['exe_sha256'] == CANONICAL
        assert evidence['result']['comparisons'] == 768 and not evidence['result']['failures'] and not evidence['result']['exceptions']
        source = 'source/game/Peds/CPlayerPed.h'
        assert hashlib.sha256((ROOT / source).read_bytes()).hexdigest() == evidence['implementation_sha256']
        for path, digest in evidence['additional_source_sha256'].items():
            assert hashlib.sha256((ROOT / path).read_bytes()).hexdigest() == digest, path
        methods = [('GetFieldEBC','005C1C90'),('GetBlockEC0','005C1CA0'),('GetBlockED0','005C1CB0'),('SetFieldEBC','005C1CC0'),('SetFieldEF0','005C1CD0'),('CopyBlockEC0','005C1D90'),('CopyBlockED0','005C1DD0'),('ReturnZeroSlot48','003BDC00'),('ReturnOneSlot74','008FAEE0'),('AdvanceFieldEE0','005BF5F0')]
        methods += [('TestFieldEE4','005BF5D0'),('ResetFieldEEC','005BF640')]
        for name, rva in methods:
            catalog = [row for row in catalog if not (row['class'] == 'CPlayerPed' and row['rva'].lower() == ('0x'+rva).lower())]
            catalog.append({'class':'CPlayerPed','fn_name':name,'rva':'0x'+rva,'reversed':1,'locked':0,'validated':1,'type':'S','entry_kind':'runtime_reconstruction_comparison','address_checked':1,'runtime_checked':1,'reconstruction_validated':1,'standalone':0,'source':source,'evidence':evidence_path,'scope':evidence['scope']})
    for filename, evidence_path, methods in groups:
        evidence = read(evidence_path)
        if evidence_path == 'reversing/CPlayerPed/evidence/actions-validation.json':
            assert evidence['original_full_body'] and evidence['comparisons'] == 42320
            assert evidence['per_method_comparisons'] == 21160 and evidence['failures'] == 0
            assert evidence['fault_comparisons'] == 7460 and evidence['fault_address'] == '0x415'
            assert not evidence['runtime_checked'] and evidence['scope']['isolated_only']
            assert all(any(int(entry['va'], 16) == int(rva, 16) + 0x400000 for entry in evidence['methods']) for _, rva in methods)
        else:
            assert evidence['passed'] and evidence['failures'] == 0
        source = 'source/game/Peds/' + filename.split(':')[0]
        expected = evidence.get('implementation_sha256')
        if expected is None:
            expected = evidence.get('hashes', evidence.get('source_sha256', {})).get(source)
        assert hashlib.sha256((ROOT / source).read_bytes()).hexdigest() == expected or revalidated(evidence_path), source
        exe_hash = evidence.get('exe_sha256')
        if exe_hash is None:
            fixture_path = evidence.get('fixture', evidence.get('fixtures'))
            exe_hash = read(fixture_path)['exe_sha256']
        assert exe_hash == CANONICAL
        # Evidence is immutable input: source matching must not rewrite prior results.
        for owner, (name, rva) in ((o, m) for o in owners.get(filename, ('CPlayerPed',)) for m in methods):
            catalog = [row for row in catalog if not (row['class'] == owner and row['rva'].lower() == ('0x'+rva).lower())]
            catalog.append(dict(
                class_=owner, fn_name=name, rva='0x'+rva, reversed=1,
                locked=0, validated=1, type='S', entry_kind='isolated_reconstruction_comparison',
                address_checked=1, runtime_checked=0, reconstruction_validated=1,
                standalone=1, source=source, evidence=evidence_path,
                scope=evidence['scope'] if evidence_path in (residue, final, ground, methods_evidence, routines) else 'Complete own caller body compared with canonical instructions; external dependencies patched to deterministic fixtures. Not a native replacement or complete class/gameplay validation.'
            ))
            catalog[-1]['class'] = catalog[-1].pop('class_')
    if '--native' in sys.argv:
        evidence_path = 'reversing/CPlayerPed/evidence/native-runtime-summary.json'
        evidence = read(evidence_path)
        result = evidence['result']
        assert evidence['passed'] and evidence['exe_sha256'] == CANONICAL
        assert result['passed'] and result['original_calls'] >= 32 and result['clone_calls'] >= 64
        assert result['restored'] and not result['exceptions']
        source = 'source/game/Peds/CPlayerPed.h'
        for path, digest in evidence['additional_source_sha256'].items():
            assert hashlib.sha256((ROOT / path).read_bytes()).hexdigest() == digest, path
        assert evidence['implementation_sha256'] == evidence['additional_source_sha256'][source]
        row = next(row for row in catalog if row['class'] == 'CPlayerPed' and int(row['rva'], 16) == 0x5C0B00)
        row.update(entry_kind='runtime_replacement_smoke', runtime_checked=1, standalone=0,
                   source=source, evidence=evidence_path, scope=evidence['scope'])
    target = ROOT / catalog_path
    with tempfile.NamedTemporaryFile(mode='w', encoding='utf-8', dir=target.parent, suffix='.tmp', delete=False) as stream:
        json.dump(catalog, stream, indent=2)
        stream.write('\n')
        temporary = stream.name
    os.replace(temporary, target)
    print('Registered source-matching isolated bodies; live validation remains separately recorded.')

if __name__ == '__main__':
    main()
