// rea decompile_all
// name: FUN_0064e930
// address: 0x64e930
// body: available
// range: 0x64e930-0x64e972 inclusive
// range: 0x64e9d3-0x64ebf8 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x64e950 (push 0x64ebf9 followed by fs-segment stack chaining); handler 0x64ebf9 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0064e930(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined1 *puVar1;
  int *in_FS_OFFSET;
  undefined4 *puVar2;
  int iVar3;
  int iStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined1 local_14;
  undefined4 local_10;
  undefined1 local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = 0;
  local_20 = 0;
  local_8 = 0;
  puStack_30 = &LAB_0064ebf9;
  iStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_34;
  switch(*(undefined1 *)(*(int *)(param_4 + -4) + 0x40)) {
  default:
    iVar3 = 0;
    local_18 = *(undefined4 *)
                (PTR_PTR_00787698 + (uint)*(byte *)(*(int *)(param_4 + -4) + 0x40) * 4);
    local_14 = 0xb;
    puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00636704(*(undefined4 *)(param_4 + -4),&local_1c);
    local_10 = local_1c;
    local_c = 0xb;
    puVar2 = &local_18;
    FUN_004077e0(PTR_PTR_00786f68,&local_20);
    FUN_006341e0(local_20,puVar2,1);
    break;
  case 1:
  case 0x17:
  case 0x23:
    puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00405b08(&local_8,*(undefined4 *)(param_4 + -8));
    iVar3 = 0x64e9eb;
    FUN_0041fc18(param_1,local_8);
    break;
  case 2:
    iVar3 = 0x64ea2c;
    puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041f9a4(param_1,(int)**(short **)(param_4 + -8),0xfe);
    break;
  case 3:
  case 0xe:
    iVar3 = 0x64ea15;
    puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041f9a4(param_1,**(undefined4 **)(param_4 + -8),0xfc);
    break;
  case 4:
    iVar3 = 0x64ea43;
    puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041f9a4(param_1,**(undefined2 **)(param_4 + -8),2);
    break;
  case 5:
    iVar3 = 0x64ea5f;
    puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041fb38(param_1,**(short **)(param_4 + -8) != 0);
    break;
  case 6:
  case 7:
    iVar3 = 0x64ea73;
    puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041fb60(param_1);
    break;
  case 8:
    if (*(char *)(param_4 + 8) == '\0') {
      iVar3 = 0x64eb31;
      puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_0041fb88(param_1);
    }
    else {
      iVar3 = param_1 + 8;
      puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
      (**(code **)(**(int **)(param_4 + -0xc) + 0xa8))
                (*(int **)(param_4 + -0xc),*(undefined4 *)(param_4 + -4),
                 *(undefined4 *)(param_4 + -8),0);
    }
    break;
  case 9:
  case 10:
  case 0xb:
    if (*(char *)(param_4 + 8) == '\0') {
      iVar3 = 0x64eaef;
      puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_0041fb74(param_1);
    }
    else {
      iVar3 = param_1 + 8;
      puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
      (**(code **)(**(int **)(param_4 + -0xc) + 0xa8))
                (*(int **)(param_4 + -0xc),*(undefined4 *)(param_4 + -4),
                 *(undefined4 *)(param_4 + -8),0);
    }
    break;
  case 0xc:
  case 0xd:
    if (*(char *)(param_4 + 8) == '\0') {
      iVar3 = 0x64eb6b;
      puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
      FUN_0041b874(param_1,*(undefined4 *)(param_4 + -8));
    }
    else {
      puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
      (**(code **)(**(int **)(param_4 + -0xc) + 0xa8))
                (*(int **)(param_4 + -0xc),*(undefined4 *)(param_4 + -4),
                 *(undefined4 *)(param_4 + -8),0);
      iVar3 = param_1;
    }
    break;
  case 0xf:
  case 0x10:
  case 0x11:
  case 0x20:
    iVar3 = 0x64ea85;
    puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041fd64(param_1,*(undefined4 *)(param_4 + -8));
    break;
  case 0x18:
    iVar3 = 0x64e9ff;
    puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041fc18(param_1,**(undefined4 **)(param_4 + -8));
    break;
  case 0x19:
    iVar3 = (*(undefined4 **)(param_4 + -8))[1];
    puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041fa64(param_1,iVar3,param_3,**(undefined4 **)(param_4 + -8),iVar3);
    break;
  case 0x21:
    iVar3 = 0x64ea99;
    puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0041fc50(param_1,**(undefined4 **)(param_4 + -8));
    break;
  case 0x22:
    iVar3 = 0x64eaad;
    FUN_0041fc7c(param_1,**(undefined4 **)(param_4 + -8));
  }
  puVar1 = puStack_30;
  *in_FS_OFFSET = iVar3;
  puStack_30 = &LAB_0064ec00;
  iStack_34 = 0x64ebf0;
  FUN_00405300(&local_20,2,puVar1);
  iStack_34 = 0x64ebf8;
  FUN_004059e8(&local_8);
  return;
}

