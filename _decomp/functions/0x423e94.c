// rea decompile_all
// name: FUN_00423e94
// address: 0x423e94
// body: available
// range: 0x423e94-0x423f08 inclusive
// range: 0x423f51-0x4240f1 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x423ec0 (push 0x4240f2 followed by fs-segment stack chaining); handler 0x4240f2 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00423e94(undefined4 param_1,undefined4 param_2,char param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined1 *local_24;
  undefined1 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 *local_c;
  char local_5;
  
  puStack_34 = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = 0;
  local_18 = 0;
  local_14 = 0;
  local_10 = 0;
  puStack_38 = &LAB_004240f2;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  local_5 = param_3;
  FUN_00423834(param_4);
  local_c = (undefined4 *)FUN_00423d78(param_1,param_2,DAT_00424104);
  if (local_c == (undefined4 *)0x0) {
    FUN_00423d4c(param_2);
  }
  else {
    puVar1 = *(undefined1 **)*local_c;
    switch(*puVar1) {
    default:
      local_24 = puVar1 + 1;
      local_20 = 4;
      FUN_004125d8(PTR_DAT_00423cbc,1,PTR_PTR_00786a9c,0,&local_24);
      FUN_00404c50();
      break;
    case 1:
    case 2:
    case 7:
    case 9:
      uVar3 = FUN_004247ec(param_1,local_c);
      FUN_0041f948(param_4,uVar3,0xfc);
      break;
    case 3:
      if (local_5 == '\0') {
        iVar2 = FUN_004244f4(puVar1);
        if ((undefined *)**(int **)(iVar2 + 9) == PTR_DAT_00401000) {
          uVar3 = FUN_004247ec(param_1,local_c);
          FUN_0041fb38(param_4,uVar3);
        }
        else {
          uVar3 = FUN_004247ec(param_1,local_c);
          FUN_0041f948(param_4,uVar3,0xfc);
        }
      }
      else {
        FUN_004248bc(param_1,local_c,&local_10);
        FUN_0041fb9c(param_4,local_10);
      }
      break;
    case 4:
      FUN_00425020(param_1,local_c);
      FUN_0041fb60(param_4);
      break;
    case 5:
    case 10:
      FUN_00424df4(param_1,local_c,&local_18);
      FUN_0041fb9c(param_4,local_18);
      break;
    case 6:
      if (local_5 == '\0') {
        uVar3 = FUN_004247ec(param_1,local_c);
        FUN_0041f948(param_4,uVar3,0xfc);
      }
      else {
        FUN_00424930(param_1,local_c,0,&local_14);
        FUN_0041fb9c(param_4,local_14);
      }
      break;
    case 8:
      FUN_0041fbc8(param_4,puVar1 + 1);
      break;
    case 0xb:
      FUN_00424e60(param_1,local_c,&local_1c);
      FUN_0041fc18(param_4,local_1c);
      break;
    case 0xc:
      FUN_00425370(param_1,local_c,param_4);
      break;
    case 0x10:
      FUN_00425468(param_1,local_c);
      FUN_0041fa64(param_4);
      break;
    case 0x11:
      uVar3 = FUN_004247ec(param_1,local_c);
      FUN_004223cc(param_4,uVar3,*(undefined4 *)*local_c);
    }
  }
  puVar1 = puStack_34;
  *in_FS_OFFSET = uStack_3c;
  puStack_34 = &LAB_004240f9;
  puStack_38 = (undefined1 *)0x4240e4;
  FUN_004059e8(&local_1c,uStack_3c,puVar1);
  puStack_38 = (undefined1 *)0x4240f1;
  FUN_00405300(&local_18,3);
  return;
}

