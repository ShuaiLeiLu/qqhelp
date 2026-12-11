// rea decompile_all
// name: FUN_0050cc4c
// address: 0x50cc4c
// body: available
// range: 0x50cc4c-0x50cf66 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0050cc4c(int *param_1,int param_2,int *param_3,char param_4,int param_5)

{
  short sVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int *piVar7;
  byte bVar8;
  int aiStackY_182c [1522];
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int *local_10;
  int local_c;
  int *local_8;
  
  bVar8 = 0;
  if (param_3[10] != 0) {
    piVar5 = (int *)*param_3;
    if (piVar5 == (int *)0x0) {
      piVar5 = *(int **)(param_3[10] + 0x7a80);
    }
    if (param_4 == '\0') {
      sVar1 = *(short *)((int)param_3 + 0x2e);
    }
    else {
      sVar1 = *(short *)((int)param_3 + 0x32);
    }
    local_24 = (int)sVar1;
    local_28 = (int)(short)param_3[0xb];
    local_10 = param_3;
    local_c = param_2;
    local_8 = param_1;
    if (param_4 == '\0') {
      local_3c = 0;
    }
    else {
      iVar3 = FUN_0055aa68(param_3 + 3,0);
      local_3c = iVar3 / (*(short *)((int)local_10 + 0x1e) + 1) -
                 (int)*(short *)((int)local_10 + 0x32);
    }
    local_38 = local_10[3];
    if (piVar5 != (int *)0x0) {
      local_3c = local_10[4] + local_3c;
      FUN_00407b64(0xffffffff,0,0,&local_50,0);
      iVar3 = FUN_00406858(*local_8);
      local_24 = local_24 + -1;
      local_28 = local_28 + -1;
      iVar4 = (**(code **)(*piVar5 + 0x20))();
      if (local_24 + local_3c <= iVar4) {
        cVar2 = FUN_0050b4d0(piVar5,&local_14,&local_1c);
        if ((cVar2 != '\0') && (-1 < local_24)) {
          local_40 = local_24 + 1;
          local_20 = 0;
          do {
            local_18 = (local_20 + local_3c) * local_1c + local_14;
            if (-1 < local_28) {
              iVar4 = local_28 + 1;
              iVar6 = 0;
              do {
                local_34 = *(int *)(local_18 + (local_38 + iVar6) * 4);
                if (local_34 == 0xff00ff) {
                  if (local_50 == -1) {
                    local_48 = iVar6 + 1;
                    local_4c = local_20 + param_5;
                    local_44 = local_4c + 1;
                    local_50 = iVar6;
                  }
                  else {
                    local_48 = local_48 + 1;
                  }
                }
                else if (local_50 != -1) {
                  FUN_00406a34(local_8,PTR_DAT_004ae350,1,iVar3 + 1);
                  piVar5 = (int *)(*local_8 + iVar3 * 0x10);
                  piVar7 = piVar5 + (uint)bVar8 * -2 + 1;
                  *piVar5 = local_50;
                  *piVar7 = aiStackY_182c[(uint)bVar8 * -2 + 0x5f8];
                  piVar7[(uint)bVar8 * -2 + 1] =
                       aiStackY_182c[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 0x5f9];
                  (piVar7 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1] =
                       (aiStackY_182c + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 0x5f9)
                       [(uint)bVar8 * -2 + 1];
                  iVar3 = iVar3 + 1;
                  local_50 = -1;
                }
                iVar6 = iVar6 + 1;
                iVar4 = iVar4 + -1;
              } while (iVar4 != 0);
            }
            if (local_50 != -1) {
              FUN_00406a34(local_8,PTR_DAT_004ae350,1,iVar3 + 1);
              piVar5 = (int *)(*local_8 + iVar3 * 0x10);
              piVar7 = piVar5 + (uint)bVar8 * -2 + 1;
              *piVar5 = local_50;
              *piVar7 = aiStackY_182c[(uint)bVar8 * -2 + 0x5f8];
              piVar7[(uint)bVar8 * -2 + 1] =
                   aiStackY_182c[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 0x5f9];
              (piVar7 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1] =
                   (aiStackY_182c + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 0x5f9)
                   [(uint)bVar8 * -2 + 1];
              iVar3 = iVar3 + 1;
              local_50 = -1;
            }
            local_20 = local_20 + 1;
            local_40 = local_40 + -1;
          } while (local_40 != 0);
        }
        local_2c = FUN_004b5f40(local_10);
        local_28 = local_2c - (short)local_10[0xc];
        local_30 = local_c - local_2c;
        local_2c = local_2c + -1;
        if (-1 < local_24) {
          local_40 = local_24 + 1;
          local_20 = 0;
          do {
            local_18 = (local_20 + local_3c) * local_1c + local_14;
            if (local_28 <= local_2c) {
              iVar6 = (local_2c - local_28) + 1;
              iVar4 = local_28;
              do {
                local_34 = *(int *)(local_18 + (local_38 + iVar4) * 4);
                if (local_34 == 0xff00ff) {
                  if (local_50 == -1) {
                    local_50 = local_30 + iVar4;
                    local_48 = local_50 + 1;
                    local_4c = local_20 + param_5;
                    local_44 = local_4c + 1;
                  }
                  else {
                    local_48 = local_48 + 1;
                  }
                }
                else if (local_50 != -1) {
                  FUN_00406a34(local_8,PTR_DAT_004ae350,1,iVar3 + 1);
                  piVar5 = (int *)(*local_8 + iVar3 * 0x10);
                  piVar7 = piVar5 + (uint)bVar8 * -2 + 1;
                  *piVar5 = local_50;
                  *piVar7 = aiStackY_182c[(uint)bVar8 * -2 + 0x5f8];
                  piVar7[(uint)bVar8 * -2 + 1] =
                       aiStackY_182c[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 0x5f9];
                  (piVar7 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1] =
                       (aiStackY_182c + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 0x5f9)
                       [(uint)bVar8 * -2 + 1];
                  iVar3 = iVar3 + 1;
                  local_50 = -1;
                }
                iVar4 = iVar4 + 1;
                iVar6 = iVar6 + -1;
              } while (iVar6 != 0);
            }
            if (local_50 != -1) {
              FUN_00406a34(local_8,PTR_DAT_004ae350,1,iVar3 + 1);
              piVar5 = (int *)(*local_8 + iVar3 * 0x10);
              piVar7 = piVar5 + (uint)bVar8 * -2 + 1;
              *piVar5 = local_50;
              *piVar7 = aiStackY_182c[(uint)bVar8 * -2 + 0x5f8];
              piVar7[(uint)bVar8 * -2 + 1] =
                   aiStackY_182c[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 0x5f9];
              (piVar7 + (uint)bVar8 * -2 + 1)[(uint)bVar8 * -2 + 1] =
                   (aiStackY_182c + (uint)bVar8 * -2 + (uint)bVar8 * -2 + 0x5f9)
                   [(uint)bVar8 * -2 + 1];
              iVar3 = iVar3 + 1;
              local_50 = -1;
            }
            local_20 = local_20 + 1;
            local_40 = local_40 + -1;
          } while (local_40 != 0);
        }
      }
    }
  }
  return;
}

