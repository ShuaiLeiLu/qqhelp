// rea decompile_all
// name: FUN_0057b20c
// address: 0x57b20c
// body: available
// range: 0x57b20c-0x57b859 inclusive
// range: 0x57b85c-0x57babc inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0057b20c(int *param_1,int param_2)

{
  undefined4 *puVar1;
  int iVar2;
  bool bVar3;
  char cVar4;
  char cVar5;
  char cVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  undefined1 uVar10;
  char cVar11;
  uint uVar12;
  
  if ((((param_1 == (int *)0x0) || (param_1[7] == 0)) || (5 < param_2)) || (param_2 < 0)) {
    uVar7 = 0xfffffffe;
  }
  else {
    puVar1 = (undefined4 *)param_1[7];
    if (((param_1[3] == 0) || ((*param_1 == 0 && (param_1[1] != 0)))) ||
       ((puVar1[1] == 0x29a && (param_2 != 4)))) {
      param_1[6] = (int)PTR_s_Stream_error_0077b4fc;
      uVar7 = 0xfffffffe;
    }
    else if (param_1[4] == 0) {
      uVar7 = 0xfffffffb;
      param_1[6] = (int)PTR_s_Buffer_error_0077b508;
    }
    else {
      *puVar1 = param_1;
      iVar9 = puVar1[10];
      puVar1[10] = param_2;
      if (puVar1[1] == 0x2a) {
        if (puVar1[6] == 2) {
          iVar8 = FUN_0058153c(0,0,0);
          param_1[0xc] = iVar8;
          iVar8 = puVar1[5];
          puVar1[5] = puVar1[5] + 1;
          *(undefined1 *)(puVar1[2] + iVar8) = 0x1f;
          iVar8 = puVar1[5];
          puVar1[5] = puVar1[5] + 1;
          *(undefined1 *)(puVar1[2] + iVar8) = 0x8b;
          iVar8 = puVar1[5];
          puVar1[5] = puVar1[5] + 1;
          *(undefined1 *)(puVar1[2] + iVar8) = 8;
          if (puVar1[7] == 0) {
            iVar8 = puVar1[5];
            puVar1[5] = puVar1[5] + 1;
            *(undefined1 *)(puVar1[2] + iVar8) = 0;
            iVar8 = puVar1[5];
            puVar1[5] = puVar1[5] + 1;
            *(undefined1 *)(puVar1[2] + iVar8) = 0;
            iVar8 = puVar1[5];
            puVar1[5] = puVar1[5] + 1;
            *(undefined1 *)(puVar1[2] + iVar8) = 0;
            iVar8 = puVar1[5];
            puVar1[5] = puVar1[5] + 1;
            *(undefined1 *)(puVar1[2] + iVar8) = 0;
            iVar8 = puVar1[5];
            puVar1[5] = puVar1[5] + 1;
            *(undefined1 *)(puVar1[2] + iVar8) = 0;
            iVar8 = puVar1[5];
            puVar1[5] = puVar1[5] + 1;
            if (puVar1[0x21] == 9) {
              uVar10 = 2;
            }
            else if (((int)puVar1[0x22] < 2) && (1 < (int)puVar1[0x21])) {
              uVar10 = 0;
            }
            else {
              uVar10 = 4;
            }
            *(undefined1 *)(puVar1[2] + iVar8) = uVar10;
            iVar8 = puVar1[5];
            puVar1[5] = puVar1[5] + 1;
            *(undefined1 *)(puVar1[2] + iVar8) = 0xb;
            puVar1[1] = 0x71;
          }
          else {
            iVar8 = *(int *)puVar1[7];
            if (*(int *)(puVar1[7] + 0x2c) == 0) {
              cVar11 = '\0';
            }
            else {
              cVar11 = '\x02';
            }
            if (*(int *)(puVar1[7] + 0x10) == 0) {
              cVar4 = '\0';
            }
            else {
              cVar4 = '\x04';
            }
            if (*(int *)(puVar1[7] + 0x1c) == 0) {
              cVar5 = '\0';
            }
            else {
              cVar5 = '\b';
            }
            if (*(int *)(puVar1[7] + 0x24) == 0) {
              cVar6 = '\0';
            }
            else {
              cVar6 = '\x10';
            }
            iVar2 = puVar1[5];
            puVar1[5] = puVar1[5] + 1;
            *(char *)(puVar1[2] + iVar2) = (iVar8 != 0) + cVar11 + cVar4 + cVar5 + cVar6;
            iVar8 = puVar1[5];
            puVar1[5] = puVar1[5] + 1;
            *(undefined1 *)(puVar1[2] + iVar8) = *(undefined1 *)(puVar1[7] + 4);
            iVar8 = puVar1[5];
            puVar1[5] = puVar1[5] + 1;
            *(char *)(puVar1[2] + iVar8) = (char)((uint)*(undefined4 *)(puVar1[7] + 4) >> 8);
            iVar8 = puVar1[5];
            puVar1[5] = puVar1[5] + 1;
            *(char *)(puVar1[2] + iVar8) = (char)((uint)*(undefined4 *)(puVar1[7] + 4) >> 0x10);
            iVar8 = puVar1[5];
            puVar1[5] = puVar1[5] + 1;
            *(char *)(puVar1[2] + iVar8) = (char)((uint)*(undefined4 *)(puVar1[7] + 4) >> 0x18);
            iVar8 = puVar1[5];
            puVar1[5] = puVar1[5] + 1;
            if (puVar1[0x21] == 9) {
              uVar10 = 2;
            }
            else if (((int)puVar1[0x22] < 2) && (1 < (int)puVar1[0x21])) {
              uVar10 = 0;
            }
            else {
              uVar10 = 4;
            }
            *(undefined1 *)(puVar1[2] + iVar8) = uVar10;
            iVar8 = puVar1[5];
            puVar1[5] = puVar1[5] + 1;
            *(undefined1 *)(puVar1[2] + iVar8) = *(undefined1 *)(puVar1[7] + 0xc);
            if (*(int *)(puVar1[7] + 0x10) != 0) {
              iVar8 = puVar1[5];
              puVar1[5] = puVar1[5] + 1;
              *(undefined1 *)(puVar1[2] + iVar8) = *(undefined1 *)(puVar1[7] + 0x14);
              iVar8 = puVar1[5];
              puVar1[5] = puVar1[5] + 1;
              *(char *)(puVar1[2] + iVar8) = (char)((uint)*(undefined4 *)(puVar1[7] + 0x14) >> 8);
            }
            if (*(int *)(puVar1[7] + 0x2c) != 0) {
              iVar8 = FUN_0058153c(param_1[0xc],puVar1[2],puVar1[5]);
              param_1[0xc] = iVar8;
            }
            puVar1[8] = 0;
            puVar1[1] = 0x45;
          }
        }
        else {
          if (((int)puVar1[0x22] < 2) && (1 < (int)puVar1[0x21])) {
            if ((int)puVar1[0x21] < 6) {
              iVar8 = 1;
            }
            else if (puVar1[0x21] == 6) {
              iVar8 = 2;
            }
            else {
              iVar8 = 3;
            }
          }
          else {
            iVar8 = 0;
          }
          uVar12 = ((puVar1[0xc] + -8) * 0x10 + 8) * 0x100 | iVar8 << 6;
          if (puVar1[0x1b] != 0) {
            uVar12 = uVar12 | 0x20;
          }
          puVar1[1] = 0x71;
          FUN_0057b190(puVar1,uVar12 + (0x1f - uVar12 % 0x1f));
          if (puVar1[0x1b] != 0) {
            FUN_0057b190(puVar1,(uint)param_1[0xc] >> 0x10);
            FUN_0057b190(puVar1,param_1[0xc] & 0xffff);
          }
          iVar8 = FUN_0058121c(0,0,0);
          param_1[0xc] = iVar8;
        }
      }
      if (puVar1[1] == 0x45) {
        if (*(int *)(puVar1[7] + 0x10) == 0) {
          puVar1[1] = 0x49;
        }
        else {
          uVar12 = puVar1[5];
          while ((uint)puVar1[8] < (*(uint *)(puVar1[7] + 0x14) & 0xffff)) {
            if (puVar1[5] == puVar1[3]) {
              if ((*(int *)(puVar1[7] + 0x2c) != 0) && (uVar12 < (uint)puVar1[5])) {
                iVar8 = FUN_0058153c(param_1[0xc],puVar1[2] + uVar12,puVar1[5] - uVar12);
                param_1[0xc] = iVar8;
              }
              FUN_0057b1b8(param_1);
              uVar12 = puVar1[5];
              if (uVar12 == puVar1[3]) break;
            }
            uVar10 = *(undefined1 *)(*(int *)(puVar1[7] + 0x10) + puVar1[8]);
            iVar8 = puVar1[5];
            puVar1[5] = puVar1[5] + 1;
            *(undefined1 *)(puVar1[2] + iVar8) = uVar10;
            puVar1[8] = puVar1[8] + 1;
          }
          if ((*(int *)(puVar1[7] + 0x2c) != 0) && (uVar12 < (uint)puVar1[5])) {
            iVar8 = FUN_0058153c(param_1[0xc],puVar1[2] + uVar12,puVar1[5] - uVar12);
            param_1[0xc] = iVar8;
          }
          if (*(int *)(puVar1[7] + 0x14) == puVar1[8]) {
            puVar1[8] = 0;
            puVar1[1] = 0x49;
          }
        }
      }
      if (puVar1[1] == 0x49) {
        if (*(int *)(puVar1[7] + 0x1c) == 0) {
          puVar1[1] = 0x5b;
        }
        else {
          uVar12 = puVar1[5];
          do {
            if (puVar1[5] == puVar1[3]) {
              if ((*(int *)(puVar1[7] + 0x2c) != 0) && (uVar12 < (uint)puVar1[5])) {
                iVar8 = FUN_0058153c(param_1[0xc],puVar1[2] + uVar12,puVar1[5] - uVar12);
                param_1[0xc] = iVar8;
              }
              FUN_0057b1b8(param_1);
              uVar12 = puVar1[5];
              if (uVar12 == puVar1[3]) {
                bVar3 = true;
                break;
              }
            }
            iVar8 = puVar1[8];
            puVar1[8] = puVar1[8] + 1;
            cVar11 = *(char *)(*(int *)(puVar1[7] + 0x1c) + iVar8);
            iVar8 = puVar1[5];
            puVar1[5] = puVar1[5] + 1;
            *(char *)(puVar1[2] + iVar8) = cVar11;
            bVar3 = false;
          } while (cVar11 != '\0');
          if ((*(int *)(puVar1[7] + 0x2c) != 0) && (uVar12 < (uint)puVar1[5])) {
            iVar8 = FUN_0058153c(param_1[0xc],puVar1[2] + uVar12,puVar1[5] - uVar12);
            param_1[0xc] = iVar8;
          }
          if (!bVar3) {
            puVar1[8] = 0;
            puVar1[1] = 0x5b;
          }
        }
      }
      if (puVar1[1] == 0x5b) {
        if (*(int *)(puVar1[7] + 0x24) == 0) {
          puVar1[1] = 0x67;
        }
        else {
          uVar12 = puVar1[5];
          do {
            if (puVar1[5] == puVar1[3]) {
              if ((*(int *)(puVar1[7] + 0x2c) != 0) && (uVar12 < (uint)puVar1[5])) {
                iVar8 = FUN_0058153c(param_1[0xc],puVar1[2] + uVar12,puVar1[5] - uVar12);
                param_1[0xc] = iVar8;
              }
              FUN_0057b1b8(param_1);
              uVar12 = puVar1[5];
              if (uVar12 == puVar1[3]) {
                bVar3 = true;
                break;
              }
            }
            iVar8 = puVar1[8];
            puVar1[8] = puVar1[8] + 1;
            cVar11 = *(char *)(*(int *)(puVar1[7] + 0x24) + iVar8);
            iVar8 = puVar1[5];
            puVar1[5] = puVar1[5] + 1;
            *(char *)(puVar1[2] + iVar8) = cVar11;
            bVar3 = false;
          } while (cVar11 != '\0');
          if ((*(int *)(puVar1[7] + 0x2c) != 0) && (uVar12 < (uint)puVar1[5])) {
            iVar8 = FUN_0058153c(param_1[0xc],puVar1[2] + uVar12,puVar1[5] - uVar12);
            param_1[0xc] = iVar8;
          }
          if (!bVar3) {
            puVar1[1] = 0x67;
          }
        }
      }
      if (puVar1[1] == 0x67) {
        if (*(int *)(puVar1[7] + 0x2c) == 0) {
          puVar1[1] = 0x71;
        }
        else {
          if ((uint)puVar1[3] < puVar1[5] + 2) {
            FUN_0057b1b8(param_1);
          }
          if (puVar1[5] + 2 <= (uint)puVar1[3]) {
            iVar8 = puVar1[5];
            puVar1[5] = puVar1[5] + 1;
            *(char *)(puVar1[2] + iVar8) = (char)param_1[0xc];
            iVar8 = puVar1[5];
            puVar1[5] = puVar1[5] + 1;
            *(char *)(puVar1[2] + iVar8) = (char)((uint)param_1[0xc] >> 8);
            iVar8 = FUN_0058153c(0,0,0);
            param_1[0xc] = iVar8;
            puVar1[1] = 0x71;
          }
        }
      }
      if (puVar1[5] == 0) {
        if (((param_1[1] == 0) && (param_2 <= iVar9)) && (param_2 != 4)) {
          param_1[6] = (int)PTR_s_Buffer_error_0077b508;
          return 0xfffffffb;
        }
      }
      else {
        FUN_0057b1b8(param_1);
        if (param_1[4] == 0) {
          puVar1[10] = 0xffffffff;
          return 0;
        }
      }
      if ((puVar1[1] == 0x29a) && (param_1[1] != 0)) {
        uVar7 = 0xfffffffb;
        param_1[6] = (int)PTR_s_Buffer_error_0077b508;
      }
      else {
        if (((param_1[1] != 0) || (puVar1[0x1d] != 0)) || ((param_2 != 0 && (puVar1[1] != 0x29a))))
        {
          if (puVar1[0x22] == 2) {
            iVar9 = FUN_0057cba8(puVar1,param_2);
          }
          else if (puVar1[0x22] == 3) {
            iVar9 = FUN_0057c928(puVar1,param_2);
          }
          else {
            iVar9 = (*(code *)(&PTR_FUN_0077b51c)[puVar1[0x21] * 3])(puVar1,param_2);
          }
          if ((iVar9 == 2) || (iVar9 == 3)) {
            puVar1[1] = 0x29a;
          }
          if ((iVar9 == 0) || (iVar9 == 2)) {
            if (param_1[4] == 0) {
              puVar1[10] = 0xffffffff;
            }
            return 0;
          }
          if (iVar9 == 1) {
            if (param_2 == 1) {
              FUN_005805ac(puVar1);
            }
            else if ((param_2 != 5) && (FUN_005804f0(puVar1,0,0,0), param_2 == 3)) {
              *(undefined2 *)(puVar1[0x11] + -2 + puVar1[0x13] * 2) = 0;
              FUN_0057ab20();
              if (puVar1[0x1d] == 0) {
                puVar1[0x1b] = 0;
                puVar1[0x17] = 0;
              }
            }
            FUN_0057b1b8(param_1);
            if (param_1[4] == 0) {
              puVar1[10] = 0xffffffff;
              return 0;
            }
          }
        }
        if (param_2 == 4) {
          if ((int)puVar1[6] < 1) {
            uVar7 = 1;
          }
          else {
            if (puVar1[6] == 2) {
              iVar9 = puVar1[5];
              puVar1[5] = puVar1[5] + 1;
              *(char *)(puVar1[2] + iVar9) = (char)param_1[0xc];
              iVar9 = puVar1[5];
              puVar1[5] = puVar1[5] + 1;
              *(char *)(puVar1[2] + iVar9) = (char)((uint)param_1[0xc] >> 8);
              iVar9 = puVar1[5];
              puVar1[5] = puVar1[5] + 1;
              *(char *)(puVar1[2] + iVar9) = (char)((uint)param_1[0xc] >> 0x10);
              iVar9 = puVar1[5];
              puVar1[5] = puVar1[5] + 1;
              *(char *)(puVar1[2] + iVar9) = (char)((uint)param_1[0xc] >> 0x18);
              iVar9 = puVar1[5];
              puVar1[5] = puVar1[5] + 1;
              *(char *)(puVar1[2] + iVar9) = (char)param_1[2];
              iVar9 = puVar1[5];
              puVar1[5] = puVar1[5] + 1;
              *(char *)(puVar1[2] + iVar9) = (char)((uint)param_1[2] >> 8);
              iVar9 = puVar1[5];
              puVar1[5] = puVar1[5] + 1;
              *(char *)(puVar1[2] + iVar9) = (char)((uint)param_1[2] >> 0x10);
              iVar9 = puVar1[5];
              puVar1[5] = puVar1[5] + 1;
              *(char *)(puVar1[2] + iVar9) = (char)((uint)param_1[2] >> 0x18);
            }
            else {
              FUN_0057b190(puVar1,(uint)param_1[0xc] >> 0x10);
              FUN_0057b190(puVar1,param_1[0xc] & 0xffff);
            }
            FUN_0057b1b8(param_1);
            if (0 < (int)puVar1[6]) {
              puVar1[6] = -puVar1[6];
            }
            if (puVar1[5] == 0) {
              uVar7 = 1;
            }
            else {
              uVar7 = 0;
            }
          }
        }
        else {
          uVar7 = 0;
        }
      }
    }
  }
  return uVar7;
}

