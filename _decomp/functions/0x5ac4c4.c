// rea decompile_all
// name: FUN_005ac4c4
// address: 0x5ac4c4
// body: available
// range: 0x5ac4c4-0x5ac58d inclusive
// range: 0x5ac5b9-0x5ac5cf inclusive
// range: 0x5ac5f9-0x5ac79f inclusive
// range: 0x5ac7cb-0x5ac7f8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ac4ec (push 0x5ac7f9 followed by fs-segment stack chaining); handler 0x5ac7f9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ac56c (push 0x5ac58e followed by fs-segment stack chaining); handler 0x5ac58e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ac77f (push 0x5ac7a0 followed by fs-segment stack chaining); handler 0x5ac7a0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ac4c4(undefined4 param_1,int *param_2,undefined4 param_3,undefined4 param_4,
                 undefined2 param_5)

{
  char cVar1;
  undefined1 *puVar2;
  undefined2 extraout_var;
  int iVar3;
  undefined4 unaff_EBX;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_4c;
  undefined1 *puStack_48;
  undefined1 *puStack_44;
  undefined1 *local_40;
  undefined1 *local_3c;
  int *local_38;
  undefined4 *local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined1 *local_24;
  undefined4 local_20;
  undefined4 local_10;
  int local_c;
  undefined4 local_8;
  
  local_20 = (undefined1 *)((int)register0x00000010 + -4);
  iVar3 = 7;
  do {
    local_c = 0;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  LOCK();
  UNLOCK();
  local_24 = &LAB_005ac7f9;
  local_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_28;
  local_2c = 0x5ac4f9;
  local_8 = param_2;
  FUN_005acb14(param_1,param_2);
  local_2c = 0xff;
  local_30 = 0x5ac511;
  FUN_00406a34(&local_10,PTR_DAT_005952f4,1);
  local_2c = CONCAT22(extraout_var,param_5);
  local_30 = 1;
  local_34 = &local_10;
  local_38 = &local_c;
  local_3c = (undefined1 *)0x5ac52f;
  FUN_005ac34c(param_1,local_8,0);
  local_3c = (undefined1 *)((int)register0x00000010 + -0x14);
  local_40 = (undefined1 *)0x5ac540;
  FUN_0059998c(local_10,local_c,0);
  local_3c = (undefined1 *)0x5ac551;
  FUN_00406b9c(&local_10,unaff_EBX,PTR_DAT_005952f4);
  local_3c = (undefined1 *)0x0;
  local_40 = (undefined1 *)0x5ac561;
  FUN_005aa1a0(local_8,local_10,0xffffffff);
  puStack_44 = &LAB_005ac58e;
  puStack_48 = (undefined1 *)*in_FS_OFFSET;
  *in_FS_OFFSET = &puStack_48;
  uStack_4c = 0;
  local_40 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_8 + 0xb0))(local_8,&local_10,5);
  puVar2 = puStack_44;
  *in_FS_OFFSET = uStack_4c;
  switch(*(undefined1 *)(local_10 + 1)) {
  case 0:
    break;
  case 1:
    puStack_44 = (undefined1 *)0x5ac606;
    FUN_004077e0(PTR_PTR_00786ac4,(int)register0x00000010 + -0x1c,puVar2);
    puStack_44 = (undefined1 *)0x5ac615;
    FUN_00594e4c(PTR_PTR_005a734c,1,unaff_EDI);
    puStack_44 = (undefined1 *)0x5ac61a;
    FUN_00404c50();
    break;
  case 2:
    puStack_44 = (undefined1 *)0x5ac62c;
    FUN_004077e0(PTR_PTR_007865ac,&local_20,puVar2);
    puStack_44 = (undefined1 *)0x5ac63b;
    FUN_00594e4c(PTR_PTR_005a73b8,1,local_20);
    puStack_44 = (undefined1 *)0x5ac640;
    FUN_00404c50();
    break;
  case 3:
    puStack_44 = (undefined1 *)0x5ac652;
    FUN_004077e0(PTR_PTR_00786744,&local_24,puVar2);
    puStack_44 = (undefined1 *)0x5ac661;
    FUN_00594e4c(PTR_PTR_005a7428,1,local_24);
    puStack_44 = (undefined1 *)0x5ac666;
    FUN_00404c50();
    break;
  case 4:
    puStack_44 = (undefined1 *)0x5ac678;
    FUN_004077e0(PTR_PTR_00787194,&local_28,puVar2);
    puStack_44 = (undefined1 *)0x5ac687;
    FUN_00594e4c(PTR_PTR_005a749c,1,local_28);
    puStack_44 = (undefined1 *)0x5ac68c;
    FUN_00404c50();
    break;
  case 5:
    puStack_44 = (undefined1 *)0x5ac69e;
    FUN_004077e0(PTR_PTR_00786b1c,&local_2c,puVar2);
    puStack_44 = (undefined1 *)0x5ac6ad;
    FUN_00594e4c(PTR_PTR_005a7510,1,local_2c);
    puStack_44 = (undefined1 *)0x5ac6b2;
    FUN_00404c50();
    break;
  case 6:
    puStack_44 = (undefined1 *)0x5ac6c4;
    FUN_004077e0(PTR_PTR_00786c70,&local_30,puVar2);
    puStack_44 = (undefined1 *)0x5ac6d3;
    FUN_00594e4c(PTR_PTR_005a7588,1,local_30);
    puStack_44 = (undefined1 *)0x5ac6d8;
    FUN_00404c50();
    break;
  case 7:
    puStack_44 = (undefined1 *)0x5ac6e7;
    FUN_004077e0(PTR_PTR_007868d4,&local_34,puVar2);
    puStack_44 = (undefined1 *)0x5ac6f6;
    FUN_00594e4c(PTR_PTR_005a75f8,1,local_34);
    puStack_44 = (undefined1 *)0x5ac6fb;
    FUN_00404c50();
    break;
  case 8:
    puStack_44 = (undefined1 *)0x5ac70a;
    FUN_004077e0(PTR_PTR_00787578,&local_38,puVar2);
    puStack_44 = (undefined1 *)0x5ac719;
    FUN_00594e4c(PTR_PTR_005a7664,1,local_38);
    puStack_44 = (undefined1 *)0x5ac71e;
    FUN_00404c50();
    break;
  default:
    puStack_44 = (undefined1 *)0x5ac72d;
    FUN_004077e0(PTR_PTR_00787104,&local_3c,puVar2);
    puStack_44 = (undefined1 *)0x5ac73c;
    FUN_00594e4c(PTR_PTR_005a71ac,1,local_3c);
    puStack_44 = (undefined1 *)0x5ac741;
    FUN_00404c50();
  }
  cVar1 = *(char *)(local_10 + 3);
  if (cVar1 == '\x01') {
    local_c = 6;
  }
  else if (cVar1 == '\x03') {
    local_c = *(byte *)(local_10 + 4) + 2;
  }
  else if (cVar1 == '\x04') {
    local_c = 0x12;
  }
  puStack_48 = &LAB_005ac7a0;
  uStack_4c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_4c;
  puStack_44 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_8 + 0xb0))(local_8,&local_10,local_c + -1);
  puVar2 = local_3c;
  *in_FS_OFFSET = 0;
  *in_FS_OFFSET = puStack_44;
  local_3c = &LAB_005ac800;
  local_40 = (undefined1 *)0x5ac7e5;
  FUN_00405300(&local_40,0xb,puVar2);
  local_40 = (undefined1 *)0x5ac7f8;
  FUN_00405f54((int)register0x00000010 + -0x14,PTR_DAT_005952f4,2);
  return;
}

