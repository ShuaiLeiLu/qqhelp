// rea decompile_all
// name: FUN_0063fe84
// address: 0x63fe84
// body: available
// range: 0x63fe84-0x6400d2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x63feac (push 0x6400d3 followed by fs-segment stack chaining); handler 0x6400d3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0063fe84(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  undefined1 *puVar2;
  char cVar3;
  int iVar4;
  int *piVar5;
  undefined4 uVar6;
  int iVar7;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined1 local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  local_28 = 0;
  local_2c = 0;
  local_24 = 0;
  local_1c = 0;
  local_20 = 0;
  puStack_40 = &LAB_006400d3;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  local_8 = param_1;
  iVar4 = FUN_00635b54(param_1);
  if (-1 < iVar4 + -1) {
    iVar7 = 0;
    local_10 = iVar4;
    do {
      piVar5 = (int *)FUN_00635b1c(local_8,iVar7);
      if (*(char *)(param_4 + -1) == '\0') {
        (**(code **)(*piVar5 + 0x30))(piVar5,0);
        piVar5[0x14] = 0;
      }
      else {
        if ((byte)(*(char *)((int)piVar5 + 0x42) - 1U) < 2) {
          cVar3 = (char)piVar5[0x10];
          if ((((10 < (byte)(cVar3 - 1U)) && (1 < (byte)(cVar3 - 0x18U))) && (cVar3 != ' ')) &&
             (1 < (byte)(cVar3 - 0x24U))) {
            uVar6 = *(undefined4 *)(param_4 + -8);
            FUN_00636704(piVar5,&local_1c);
            local_18 = local_1c;
            local_14 = 0xb;
            FUN_004077e0(PTR_PTR_007869ac,&local_20);
            FUN_006341e0(local_20,&local_18,0,uVar6);
          }
          piVar5[0x14] = -1;
          piVar5[0x13] = *(int *)(*(int *)(param_4 + -8) + 0x68);
          iVar4 = (**(code **)(*piVar5 + 0x70))();
          piVar1 = (int *)(*(int *)(param_4 + -8) + 0x68);
          *piVar1 = *piVar1 + iVar4 + 1;
        }
        else if (*(char *)((int)piVar5 + 0x42) == '\x04') {
          piVar5[0x14] = -1;
        }
        else {
          local_c = 0;
          FUN_0063679c(piVar5,&local_24);
          piVar1 = *(int **)(*(int *)(param_4 + -8) + 0x3c);
          iVar4 = (**(code **)(*piVar1 + 0x54))(piVar1,local_24);
          if (iVar4 == -1) {
            uVar6 = *(undefined4 *)(param_4 + -8);
            FUN_00636704(piVar5,&local_28);
            local_18 = local_28;
            local_14 = 0xb;
            FUN_004077e0(PTR_PTR_007873e4,&local_2c);
            FUN_006341e0(local_2c,&local_18,0,uVar6);
          }
          else {
            local_c = FUN_006355dc(*(undefined4 *)(*(int *)(param_4 + -8) + 0x3c),iVar4);
          }
          if (*(char *)((int)piVar5 + 0x42) == '\x03') {
            iVar4 = FUN_00634b3c(local_c);
            piVar5[0x14] = iVar4;
          }
          else {
            piVar5[0x14] = iVar4 + *(int *)(*(int *)(param_4 + -8) + 0x98);
          }
          uVar6 = FUN_00635b1c(local_8,iVar7);
          (**(code **)(**(int **)(param_4 + -8) + 0x88))(*(int **)(param_4 + -8),uVar6,local_c);
          if (*(char *)(local_c + 0x20) != '\0') {
            *(undefined1 *)(*(int *)(param_4 + -8) + 0xa4) = 1;
          }
          cVar3 = (**(code **)(*piVar5 + 0xd4))();
          if (cVar3 != '\0') {
            iVar4 = FUN_00634bc4(local_c);
            piVar5[0x12] = iVar4;
            piVar5[0x13] = *(int *)(*(int *)(param_4 + -8) + 0x74);
            piVar1 = (int *)(*(int *)(param_4 + -8) + 0x74);
            *piVar1 = *piVar1 + 1;
          }
        }
        (**(code **)(*piVar5 + 0x30))(piVar5,1);
      }
      iVar4 = FUN_00635b1c(local_8,iVar7);
      if ((byte)(*(char *)(iVar4 + 0x40) - 0x1aU) < 2) {
        piVar5 = (int *)FUN_00635b1c(local_8,iVar7);
        (**(code **)(*piVar5 + 0xe0))();
        FUN_0063fe84();
      }
      iVar7 = iVar7 + 1;
      local_10 = local_10 + -1;
    } while (local_10 != 0);
  }
  puVar2 = puStack_3c;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_006400da;
  puStack_40 = (undefined1 *)0x6400d2;
  FUN_00405300(&local_2c,5,puVar2);
  return;
}

