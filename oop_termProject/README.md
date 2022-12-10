# oop_TermProject
변경 사항

1) 불필요한 상속관계 제거
2) System 전반을 관리하는 class 추가
    -> DVD의 모든 기능을 System 클래스에서 처리하도록 구현
3) 고객이 빌린 리스트 항목을 관리하기 위해 파일 구조 변경 (빌린 항목도 파일로 관리하게 끔 변경)
    예시)
    kimMinGin,kim,1234,VIP,2,Collateral,Superman
    2 -> 빌린갯수
    Collateral,Superman 빌린 영화 제목들
4) 파일 데이터의 칼럼 설명은 필요하지 않아서 삭제
5) 파일 파서 마지막 라인 못읽어 오는 문제 수정

6) 빌린 영화에 대한 처리를 간소화 하기 위해 빌린 리스트를 Movie 객체로 관리하는게 아니라 string으로 관리하도록 수정

7) 메뉴 항목 추가

8) 고객이 빌린 항목을 반납할 수 있도록 기능 추가

9) 회원 가입이 되도록 수정

10) 영화 삭제 / 추가 기능 추가

11) 회원등급 변경 기능 추가

12) 불필요 변수 제거

13) 상속은 private 상속이 아니라 public 상속이 되도록 수정

14) user.txt 항목
    administrator,admin,1234,VIP,0
    맨 첫번째 있는 이 내용이 관리자 계정이다.
    이름,id,비밀번호,회원등급,대여한영화개수 로 이루어져있다.
    그리고 영화를 대여하면 마지막에 계속 추가되는 형식이다.
    ex) JoSungHun,jo,1234,VIP,3,Doctor Strange,aa aa,BlackAdam
