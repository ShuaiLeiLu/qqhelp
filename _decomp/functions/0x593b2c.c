// rea decompile_all
// name: FUN_00593b2c
// address: 0x593b2c
// body: available
// range: 0x593b2c-0x593bc3 inclusive
// range: 0x593bf5-0x593df7 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x593b50 (push 0x593df8 followed by fs-segment stack chaining); handler 0x593df8 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00593b2c(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4)

{
  undefined1 *puVar1;
  undefined *puVar2;
  int iVar3;
  char cVar4;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_24;
  undefined *local_20;
  undefined1 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_24 = 0;
  local_18 = 0;
  puStack_34 = &LAB_00593df8;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  uVar5 = 0;
  *param_4 = 0;
  local_c = *(undefined4 *)(param_1[0xe] + 0x3c);
  local_14 = param_2;
  local_10 = param_3;
  local_8 = param_1;
  puVar2 = (undefined *)FUN_00593758(param_1,param_2);
  if ((int)puVar2 < 0x11) {
    cVar4 = (char)puVar2;
    switch((uint)puVar2 & 0xff) {
    case 0:
    case 9:
    case 10:
    case 0xb:
    case 0xc:
      if (cVar4 == '\0') {
        uVar5 = FUN_005939fc(PTR_LAB_00586fc8);
      }
      if (cVar4 == '\t') {
        uVar5 = FUN_005939fc(PTR_LAB_00587da0);
      }
      if (cVar4 == '\v') {
        uVar5 = FUN_005939fc(PTR_LAB_00588258);
      }
      if (cVar4 == '\f') {
        uVar5 = FUN_005939fc(PTR_LAB_005884b0);
      }
      if (cVar4 == '\n') {
        uVar5 = FUN_005939fc(PTR_LAB_00587ffc);
      }
      FUN_00593a9c(uVar5);
      break;
    case 1:
      iVar3 = FUN_005939fc(PTR_PTR_00586b34);
      uVar5 = FUN_005939d0(local_14);
      *(undefined4 *)(iVar3 + 0x10) = uVar5;
      FUN_00593af8(*(undefined4 *)(iVar3 + 0xc));
      break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 0xd:
    case 0xe:
      if (cVar4 == '\x02') {
        uVar5 = FUN_005939fc(PTR_PTR_00586458);
      }
      if (cVar4 == '\x03') {
        uVar5 = FUN_005939fc(PTR_PTR_00587470);
      }
      if (cVar4 == '\x04') {
        uVar5 = FUN_005939fc(PTR_PTR_005876b4);
      }
      if (cVar4 == '\x0e') {
        uVar5 = FUN_005939fc(PTR_PTR_0058669c);
      }
      if (cVar4 == '\x05') {
        uVar5 = FUN_005939fc(PTR_PTR_005878f4);
      }
      if (cVar4 == '\r') {
        uVar5 = FUN_005939fc(PTR_PTR_0058870c);
      }
      FUN_00593adc(uVar5);
      break;
    case 6:
    case 7:
      if (cVar4 == '\x06') {
        uVar5 = FUN_005939fc(PTR_LAB_00587218);
      }
      if (cVar4 == '\a') {
        uVar5 = FUN_005939fc(PTR_LAB_00588958);
      }
      FUN_00593a4c(uVar5);
      break;
    case 8:
      iVar3 = FUN_005939fc(PTR_LAB_00587b50);
      FUN_00593a4c(iVar3);
      uVar5 = FUN_005939d0(local_14);
      *(undefined4 *)(iVar3 + 0x1c) = uVar5;
      FUN_00593adc(*(undefined4 *)(iVar3 + 0x20));
      FUN_00593af8(*(undefined4 *)(iVar3 + 0x24));
      FUN_00593af8(*(undefined4 *)(iVar3 + 0x28));
      break;
    case 0xf:
      uVar5 = FUN_005939fc(PTR_PTR_005868e8);
      FUN_00593af8(uVar5);
      break;
    case 0x10:
      break;
    default:
      local_20 = (&PTR_s_Element_0077f354)[(uint)puVar2 & 0xff];
      local_1c = 0xb;
      FUN_0040e878(s_unknown__s_00593e34,&local_20,0,&local_24);
      (**(code **)(*local_8 + 0x30))(local_8,local_8,3,local_24);
    }
  }
  else {
    local_1c = 0;
    local_20 = puVar2;
    FUN_0040e878(s_unknown_element_type__d_00593e14,&local_20,0,&local_18);
    (**(code **)(*local_8 + 0x30))(local_8,local_8,3,local_18);
  }
  puVar1 = puStack_30;
  *in_FS_OFFSET = uStack_38;
  puStack_30 = &LAB_00593dff;
  puStack_34 = (undefined1 *)0x593def;
  FUN_004052dc(&local_24,uStack_38,puVar1);
  puStack_34 = (undefined1 *)0x593df7;
  FUN_004052dc(&local_18);
  return;
}

