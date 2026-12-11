// rea decompile_all
// name: FUN_005ad328
// address: 0x5ad328
// body: available
// range: 0x5ad328-0x5ad3ad inclusive
// range: 0x5ad4fe-0x5ad675 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5ad34e (push 0x5ad676 followed by fs-segment stack chaining); handler 0x5ad676 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005ad328(undefined4 param_1,int *param_2)

{
  undefined1 uVar1;
  undefined4 *puVar2;
  undefined1 *puVar3;
  char cVar4;
  undefined4 uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 *puStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 *puStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined4 uStack_24;
  int local_c;
  undefined4 local_8;
  
  uStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 9;
  do {
    local_c = 0;
    local_8 = local_8 + -1;
  } while (local_8 != 0);
  LOCK();
  UNLOCK();
  puStack_28 = &LAB_005ad676;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  uStack_30 = 0xff;
  puStack_34 = (undefined4 *)0x5ad369;
  FUN_00406a34(&local_c,PTR_DAT_005952f4,1);
  uStack_30 = 0x5ad379;
  cVar4 = FUN_005a501c(param_2[0x36],0);
  if (cVar4 != '\0') {
    uStack_30 = 0;
    puStack_34 = (undefined4 *)0x5ad397;
    (**(code **)(*param_2 + 0xb0))(param_2,&local_c,4);
    switch(*(undefined1 *)(local_c + 1)) {
    case 0:
      break;
    case 1:
      puStack_34 = (undefined4 *)0x5ad3e4;
      FUN_004077e0(PTR_PTR_00786ac4,&uStack_24);
      puStack_34 = (undefined4 *)0x5ad3f3;
      FUN_00594e4c(PTR_PTR_005a734c,1,uStack_24);
      puStack_34 = (undefined4 *)0x5ad3f8;
      FUN_00404c50();
      break;
    case 2:
      puStack_34 = (undefined4 *)0x5ad40a;
      FUN_004077e0(PTR_PTR_007865ac,&puStack_28);
      puStack_34 = (undefined4 *)0x5ad419;
      FUN_00594e4c(PTR_PTR_005a73b8,1,puStack_28);
      puStack_34 = (undefined4 *)0x5ad41e;
      FUN_00404c50();
      break;
    case 3:
      puStack_34 = (undefined4 *)0x5ad430;
      FUN_004077e0(PTR_PTR_00786744,&uStack_2c);
      puStack_34 = (undefined4 *)0x5ad43f;
      FUN_00594e4c(PTR_PTR_005a7428,1,uStack_2c);
      puStack_34 = (undefined4 *)0x5ad444;
      FUN_00404c50();
      break;
    case 4:
      puStack_34 = (undefined4 *)0x5ad456;
      FUN_004077e0(PTR_PTR_00787194,&uStack_30);
      puStack_34 = (undefined4 *)0x5ad465;
      FUN_00594e4c(PTR_PTR_005a749c,1,uStack_30);
      puStack_34 = (undefined4 *)0x5ad46a;
      FUN_00404c50();
      break;
    case 5:
      puStack_34 = (undefined4 *)0x5ad47c;
      FUN_004077e0(PTR_PTR_00786b1c,&puStack_34);
      puVar2 = puStack_34;
      puStack_34 = (undefined4 *)0x5ad48b;
      FUN_00594e4c(PTR_PTR_005a7510,1,puVar2);
      puStack_34 = (undefined4 *)0x5ad490;
      FUN_00404c50();
      break;
    case 6:
      puStack_34 = (undefined4 *)0x5ad4a2;
      FUN_004077e0(PTR_PTR_00786c70,&uStack_38);
      puStack_34 = (undefined4 *)0x5ad4b1;
      FUN_00594e4c(PTR_PTR_005a7588,1,uStack_38);
      puStack_34 = (undefined4 *)0x5ad4b6;
      FUN_00404c50();
      break;
    case 7:
      puStack_34 = (undefined4 *)0x5ad4c5;
      FUN_004077e0(PTR_PTR_007868d4,&uStack_3c);
      puStack_34 = (undefined4 *)0x5ad4d4;
      FUN_00594e4c(PTR_PTR_005a75f8,1,uStack_3c);
      puStack_34 = (undefined4 *)0x5ad4d9;
      FUN_00404c50();
      break;
    case 8:
      puStack_34 = (undefined4 *)0x5ad4e8;
      FUN_004077e0(PTR_PTR_00787578,&puStack_40);
      puStack_34 = (undefined4 *)0x5ad4f7;
      FUN_00594e4c(PTR_PTR_005a7664,1,puStack_40);
      puStack_34 = (undefined4 *)0x5ad4fc;
      FUN_00404c50();
      break;
    default:
      puStack_34 = (undefined4 *)0x5ad50b;
      FUN_004077e0(PTR_PTR_00787104,&local_44);
      puStack_34 = (undefined4 *)0x5ad51a;
      FUN_00594e4c(PTR_PTR_005a71ac,1,local_44);
      puStack_34 = (undefined4 *)0x5ad51f;
      FUN_00404c50();
    }
    cVar4 = *(char *)(local_c + 3);
    if (cVar4 == '\x01') {
      local_8 = 6;
    }
    else if (cVar4 == '\x03') {
      local_8 = *(byte *)(local_c + 4) + 2;
    }
    else {
      local_8 = 0x12;
    }
    puStack_34 = (undefined4 *)0x0;
    uStack_38 = 0x5ad566;
    uVar5 = (**(code **)(*param_2 + 0xb0))(param_2,&local_c,local_8);
    if (cVar4 == '\x01') {
      uStack_30 = 0;
      puStack_34 = (undefined4 *)0x5ad585;
      FUN_00599a34(local_c,0,&local_48);
      puStack_34 = (undefined4 *)0x5ad5a9;
      FUN_005a4e10(param_2[0x36],local_48,
                   CONCAT11(*(undefined1 *)(local_c + 4),*(undefined1 *)(local_c + 5)));
    }
    else if (cVar4 == '\x03') {
      uVar1 = *(undefined1 *)((int)param_2 + 0x107);
      uStack_30 = CONCAT31((int3)((uint)uVar5 >> 8),uVar1);
      puStack_34 = &local_4c;
      uStack_38 = 0;
      uStack_3c = 0;
      puStack_40 = &local_50;
      local_44 = 0x5ad5d7;
      FUN_00599b78(local_c,0,local_8 + -2);
      local_44 = 0x5ad5e9;
      FUN_005a3160(*(undefined4 *)PTR_DAT_007874fc,local_50,uVar1);
      puStack_40 = (undefined4 *)0x5ad60d;
      FUN_005a4e10(param_2[0x36],local_4c,
                   CONCAT11(*(undefined1 *)(local_c + 4),*(undefined1 *)(local_c + 5)));
    }
    else {
      uStack_30 = 0x5ad61c;
      FUN_00599aec(local_c,(int)register0x00000010 + -0x1e,0);
      uStack_30 = 1;
      puStack_34 = (undefined4 *)0x5ad629;
      FUN_00597f04((int)register0x00000010 + -0x1e,&local_54);
      puStack_34 = (undefined4 *)0x5ad64d;
      FUN_005a4e10(param_2[0x36],local_54,
                   CONCAT11(*(undefined1 *)(local_c + 0x10),*(undefined1 *)(local_c + 0x11)));
    }
  }
  puVar3 = uStack_24;
  *in_FS_OFFSET = uStack_2c;
  uStack_24 = &LAB_005ad67d;
  puStack_28 = (undefined1 *)0x5ad667;
  FUN_00405300(&local_54,0xd,puVar3);
  puStack_28 = (undefined1 *)0x5ad675;
  FUN_00406b60(&local_c,PTR_DAT_005952f4);
  return;
}

